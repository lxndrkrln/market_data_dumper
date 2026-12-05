#include "trade_worker.hpp"

bool TradeWorker::take_massage() {
    //std::cout << "--вызов take_massage--" << std::endl;
    auto bufer = q.pop();

    if (!bufer) {
        return false;
    }

    const auto json = nlohmann::json::parse(bufer->first.get<std::string>());
    (void)event_type.Append(json.at("e").get<std::string>());
    (void)event_time.Append(json.at("E").get<std::int64_t>());
    (void)symbol.Append(json.at("s").get<std::string>());
    (void)trade_id.Append(json.at("t").get<std::int64_t>());
    (void)price.Append(json.at("p").get<std::string>());
    (void)quantity.Append(json.at("q").get<std::string>());
    (void)trade_time.Append(json.at("T").get<std::int64_t>());
    (void)buyer_is_maker.Append(json.at("m").get<bool>());
    (void)recv_ts_ns.Append(bufer->second);
    //std::cout << "--обработал--" << std::endl;
    return true;
};

arrow::Status TradeWorker::save_batch() {
        // 1. Описываем имена и типы колонок.
        auto schema = arrow::schema({
            arrow::field("event_type", arrow::utf8()),
            arrow::field("event_time", arrow::int64()),
            arrow::field("symbol", arrow::utf8()),
            arrow::field("trade_id", arrow::int64()),
            arrow::field("price", arrow::utf8()),
            arrow::field("quantity", arrow::utf8()),
            arrow::field("trade_time", arrow::int64()),
            arrow::field("buyer_is_maker", arrow::boolean()),
            arrow::field("recv_ts_ns", arrow::int64())
        });
        // 2. Запоминаем число строк и забираем готовые колонки.
        const auto rows = trade_id.length();

        ARROW_ASSIGN_OR_RAISE(auto event_types, event_type.Finish());
        ARROW_ASSIGN_OR_RAISE(auto event_times, event_time.Finish());
        ARROW_ASSIGN_OR_RAISE(auto symbols, symbol.Finish());
        ARROW_ASSIGN_OR_RAISE(auto trade_ids, trade_id.Finish());
        ARROW_ASSIGN_OR_RAISE(auto prices, price.Finish());
        ARROW_ASSIGN_OR_RAISE(auto quantities, quantity.Finish());
        ARROW_ASSIGN_OR_RAISE(auto trade_times, trade_time.Finish());
        ARROW_ASSIGN_OR_RAISE(auto maker_flags, buyer_is_maker.Finish());
        ARROW_ASSIGN_OR_RAISE(auto receive_times, recv_ts_ns.Finish());

        // 3. Собираем батч. Порядок колонок совпадает со схемой.
        auto batch = arrow::RecordBatch::Make(schema, rows, {
            event_types, event_times, symbols, trade_ids, prices,
            quantities, trade_times, maker_flags, receive_times
        });
        ARROW_RETURN_NOT_OK(batch->Validate());

        ARROW_ASSIGN_OR_RAISE(auto file,
        arrow::io::FileOutputStream::Open("trades_test.orc"));
        ARROW_ASSIGN_OR_RAISE(auto writer,
            arrow::adapters::orc::ORCFileWriter::Open(file.get()));

        ARROW_RETURN_NOT_OK(writer->Write(*batch));
        ARROW_RETURN_NOT_OK(writer->Close());
        return file->Close();
    }