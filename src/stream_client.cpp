#include "streamclient/stream_client.hpp"
#include "streamclient/sse_parser.hpp"
#include <chrono>
#include <sstream>

namespace streamclient {

StreamClient::StreamClient(EventLoop& ui_loop, std::size_t) : ui_loop_(ui_loop), cache_(128) {}

StreamClient::~StreamClient() { shutdown(); }

void StreamClient::send_prompt(std::string conversation_id, std::string prompt, StreamCallbacks callbacks) {
    if (stopped_.load(std::memory_order_acquire)) {
        if (callbacks.on_error) {
            ui_loop_.post([callbacks]() { callbacks.on_error("client stopped"); });
        }
        return;
    }
    detached_workers_.emplace_back([this, conversation_id = std::move(conversation_id), prompt = std::move(prompt), callbacks = std::move(callbacks)]() mutable {
        SseParser parser;
        std::vector<std::string> tokens = {"分析", "请求", "：", prompt, " -> ", "完成"};
        std::string full;
        for (const auto& token : tokens) {
            if (stopped_.load(std::memory_order_acquire)) {
                return;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
            std::string frame = "event: token\ndata: " + token + "\n\n";
            for (const auto& event : parser.feed(frame)) {
                if (event.event == "token") {
                    full += event.data;
                    if (callbacks.on_token) {
                        ui_loop_.post([callbacks, data = event.data]() { callbacks.on_token(data); });
                    }
                }
            }
        }
        cache_.put(conversation_id, full);
        if (callbacks.on_complete) {
            ui_loop_.post([callbacks, full]() { callbacks.on_complete(full); });
        }
    });
}

void StreamClient::shutdown() {
    stopped_.store(true, std::memory_order_release);
    for (auto& worker : detached_workers_) {
        if (worker.joinable()) {
            worker.join();
        }
    }
    detached_workers_.clear();
}

std::size_t StreamClient::cache_size() const noexcept { return cache_.size(); }

}  // namespace streamclient
