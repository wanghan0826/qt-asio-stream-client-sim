#pragma once
#include "streamclient/event_loop.hpp"
#include "streamclient/response_cache.hpp"
#include <atomic>
#include <functional>
#include <memory>
#include <string>
#include <thread>
#include <vector>

namespace streamclient {

struct StreamCallbacks {
    std::function<void(std::string)> on_token;
    std::function<void(std::string)> on_complete;
    std::function<void(std::string)> on_error;
};

class StreamClient {
public:
    explicit StreamClient(EventLoop& ui_loop, std::size_t worker_count = 2);
    ~StreamClient();
    StreamClient(const StreamClient&) = delete;
    StreamClient& operator=(const StreamClient&) = delete;

    void send_prompt(std::string conversation_id, std::string prompt, StreamCallbacks callbacks);
    void shutdown();
    std::size_t cache_size() const noexcept;

private:
    EventLoop& ui_loop_;
    ResponseCache cache_;
    std::atomic<bool> stopped_{false};
    std::vector<std::thread> detached_workers_;
};

}  // namespace streamclient
