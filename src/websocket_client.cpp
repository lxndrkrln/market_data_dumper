#include "websocket_client.hpp"

void  WebsocketClient::connect() {
    std::cout << "--Подключаемся к серверу--" << std::endl;
    boost::asio::ip::tcp::resolver dns_resolver(this->io); //шнырь ip адресов
    const auto addresses = dns_resolver.resolve("data-stream.binance.vision", "443"); // напрягаем шныря разнюхать ip
    boost::asio::ssl::context tls_context(boost::asio::ssl::context::tls_client); //тут лежат настройки всякой хуйни
    tls_context.set_default_verify_paths(); //говорим ей делать все по базе
    tls_context.set_verify_mode(boost::asio::ssl::verify_peer); //включает проверку сервера по нашим сертификатам
    boost::asio::ssl::stream<boost::asio::ip::tcp::socket> tls_stream(io, tls_context); // задаем канал по нашим правилам
    tls_stream.set_verify_callback(boost::asio::ssl::host_name_verification("data-stream.binance.vision"));//говорим имя того, к кому мы идем в гости
    auto connected_endpoint = boost::asio::connect(tls_stream.next_layer(), addresses); // получаем ip куда будем стучаться
    //std::cout << "ip = " << connected_endpoint.address().to_string() << std::endl;

    if (! SSL_set_tlsext_host_name(tls_stream.native_handle(), "data-stream.binance.vision")) {
        throw std::runtime_error("error");
    }
    tls_stream.handshake(boost::asio::ssl::stream_base::client);//рукопожатуемся. но с нашим вышибалой
    ws.emplace(std::move(tls_stream)); //бедолаги отдают узды правления соединением ВСу
    ws->handshake("data-stream.binance.vision", "/ws/btcusdt@trade"); // теперь мистер сайт здоровается с важным вебсокетом
    std::cout << "--подключение работает--" << std::endl;
}

void WebsocketClient::read_massage() {
    ws->read(buffer);
    const auto received_at = std::chrono::system_clock::now();
    const auto recv_ts_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(received_at.time_since_epoch()).count();
    nlohmann::json raw_massage( boost::beast::buffers_to_string(buffer.data()));
    msg = Pair( raw_massage, recv_ts_ns);
    buffer.consume(buffer.size());
    //std::cout << "--прочитал с сайта" << std::endl;
};

void WebsocketClient::put_on_queue(MessageQueue& q) {
    q.push(msg);
};