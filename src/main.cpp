#include <iostream>
#include <string>
#include <chrono>
#include <queue>
#include <thread>
#include "trade_message.hpp"
#include "message_queue.hpp"
#include "websocket_client.hpp"
#include "trade_worker.hpp"


arrow::Status print_orc_file(const std::string& path) {
    ARROW_ASSIGN_OR_RAISE(auto file, arrow::io::ReadableFile::Open(path));
    ARROW_ASSIGN_OR_RAISE(auto reader,
        arrow::adapters::orc::ORCFileReader::Open(
            file, arrow::default_memory_pool()));
    ARROW_ASSIGN_OR_RAISE(auto table, reader->Read());

    for (int col = 0; col < table->num_columns(); ++col) {
        std::cout << (col == 0 ? "" : "\t")
                  << table->schema()->field(col)->name();
    }
    std::cout << '\n';

    for (std::int64_t row = 0; row < table->num_rows(); ++row) {
        for (int col = 0; col < table->num_columns(); ++col) {
            ARROW_ASSIGN_OR_RAISE(auto value,
                table->column(col)->GetScalar(row));
            std::cout << (col == 0 ? "" : "\t") << value->ToString();
        }
        std::cout << '\n';
    }

    return arrow::Status::OK();
}


int main() {
    std::cout << "--начлао работы--" << std::endl;
    WebsocketClient client;
    try {
        client.connect();
    }
    catch (std::exception& ex) {
        std::cout << "ошибка " <<ex.what() << std::endl;
        return 0;
    }
    MessageQueue main_queue;

    std::thread reader([&]() {
    for (int i = 0; i < 100; i++) {
        client.read_massage();
        client.put_on_queue(main_queue);
        std::cout << "--запись в очередь " << i << "--" << std::endl;
    }
    });

    int i = 0;

    TradeWorker worker(main_queue);
    std::thread writer([&]() {
    while (worker.take_massage()) {
        std::cout << "--обработал " << i++ << "--" << std::endl;
    }
    });
    reader.join();

    main_queue.close();

    writer.join();

    auto res = worker.save_batch();
    std::cout << "--файл создан--" << std::endl;

    const auto read_status = print_orc_file("trades_test.orc");
    if (!read_status.ok()) {
        std::cerr << read_status.ToString() << '\n';
        return 1;
    }

}
