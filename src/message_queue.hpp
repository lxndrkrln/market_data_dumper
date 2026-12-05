#pragma once
#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H

#include <iostream>
#include <mutex>
#include <condition_variable>
#include <queue>
#include "trade_message.hpp"

class MessageQueue {
private:
    std::queue<Pair> main_queue;
    std::mutex mx;
    bool closed;
    std::condition_variable cv;
public:
    MessageQueue() : closed(false) {};
    void push(const Pair& message);
    std::optional<Pair> pop();
    void close();
};




#endif

