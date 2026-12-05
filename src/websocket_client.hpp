#pragma once
#ifndef WEBSOCKET_CLIENT_H
#define WEBSOCKET_CLIENT_H
#include "trade_message.hpp"
#include <iostream>
#include <string>
#include <queue>
#include <stdexcept>
#include "websocket_client.hpp"
//#include "trade_worker.hpp"
#include "message_queue.hpp"
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <openssl/ssl.h>
#include <boost/beast/websocket.hpp>
#include <boost/beast/websocket/ssl.hpp>
#include <boost/beast/core.hpp>
#include <nlohmann/json.hpp>


using WebSocket = boost::beast::websocket::stream<boost::asio::ssl::stream<boost::asio::ip::tcp::socket>>;

class WebsocketClient {
private:
    boost::asio::io_context io;
    std::optional<WebSocket> ws;
    boost::beast::flat_buffer buffer;
    Pair msg;
public:
    void connect();
    void read_massage();
    void put_on_queue(MessageQueue & q);
};
#endif //WEBSOCKET_CLIENT_H