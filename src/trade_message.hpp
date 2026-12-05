
#pragma once
#ifndef MARKET_DATA_DUMPER_TRADE_MESSAGE_H
#define MARKET_DATA_DUMPER_TRADE_MESSAGE_H


#include <cstdint>
#include <utility>
#include <nlohmann/json.hpp>

using Pair = std::pair<nlohmann::json, std::int64_t>;


#endif //MARKET_DATA_DUMPER_TRADE_MESSAGE_H
