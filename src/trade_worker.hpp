#pragma once
#ifndef MARKET_DATA_DUMPER_TRADE_WORKER_H
#define MARKET_DATA_DUMPER_TRADE_WORKER_H
#include "websocket_client.hpp"
#include <arrow/api.h>
#include <arrow/io/file.h>
#include <arrow/adapters/orc/adapter.h>
#include <arrow/io/file.h>
#include "trade_message.hpp"


class TradeWorker {
private:
    arrow::StringBuilder event_type;       // e — тип события
    arrow::Int64Builder event_time;        // E — время события
    arrow::StringBuilder symbol;           // s — торговая пара
    arrow::Int64Builder trade_id;          // t — ID сделки
    arrow::StringBuilder price;            // p — цена
    arrow::StringBuilder quantity;         // q — объём
    arrow::Int64Builder trade_time;        // T — время сделки
    arrow::BooleanBuilder buyer_is_maker;  // m — покупатель был мейкером
    arrow::Int64Builder recv_ts_ns;        // время получения в нс
    MessageQueue& q;
public:
    TradeWorker(MessageQueue& q) : q(q) {};
    bool take_massage();
    arrow::Status save_batch();
};



#endif //MARKET_DATA_DUMPER_TRADE_WORKER_H
