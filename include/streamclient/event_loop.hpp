#pragma once
#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>

namespace streamclient {

class EventLoop {
public:
    using Task = std::function<void()>;
    void post(Task task);
    bool run_one();
    void run_until_idle();
    void stop();
    std::size_t pending() const;

private:
    mutable std::mutex mutex_;
    std::condition_variable cv_;
    std::queue<Task> tasks_;
    bool stopped_ = false;
};

}  // namespace streamclient
