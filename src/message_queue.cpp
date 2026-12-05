#include "message_queue.hpp"

void MessageQueue::push(const Pair& message) {
    std::lock_guard<std::mutex> lock(mx);
    main_queue.push(message);
    cv.notify_one();
    //std::cout << "--положил в очередь--" << std::endl;
};

std::optional<Pair> MessageQueue::pop() {
    //std::cout << "--вызвался pop--" << std::endl;
    std::unique_lock<std::mutex> lock(mx);
    cv.wait(lock, [this] { return closed || !main_queue.empty(); });
    if (main_queue.empty()) {
        return std::nullopt;
    }
    Pair message = std::move(main_queue.front());
    main_queue.pop();
    return message;
};

void MessageQueue::close() {
    {
        std::lock_guard<std::mutex> lock(mx);
        closed = true;
    }
    cv.notify_all();
}