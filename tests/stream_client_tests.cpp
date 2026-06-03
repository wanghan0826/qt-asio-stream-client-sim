#include "streamclient/response_cache.hpp"
#include "streamclient/sse_parser.hpp"
#include "streamclient/stream_client.hpp"
#include <cassert>
#include <chrono>
#include <iostream>
#include <thread>

int main() {
    streamclient::SseParser parser;
    auto events = parser.feed("event: token\ndata: hello\n\nevent: done\ndata: ok\n\n");
    assert(events.size() == 2);
    assert(events[0].event == "token");
    assert(events[0].data == "hello");

    streamclient::ResponseCache cache(2);
    cache.put("a", "1");
    cache.put("b", "2");
    cache.put("c", "3");
    assert(!cache.get("a"));
    assert(cache.get("c").value() == "3");

    streamclient::EventLoop loop;
    streamclient::StreamClient client(loop);
    std::string streamed;
    bool done = false;
    client.send_prompt("conv-1", "ping", {
        [&](std::string token) { streamed += token; },
        [&](std::string full) { done = true; assert(full == streamed); },
        [&](std::string error) { assert(false && "unexpected error"); }
    });
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    while (!done && std::chrono::steady_clock::now() < deadline) {
        loop.run_one();
    }
    client.shutdown();
    loop.run_until_idle();
    assert(done);
    assert(streamed.find("ping") != std::string::npos);
    assert(client.cache_size() == 1);
    std::cout << "stream_client_tests passed streamed=" << streamed << "\n";
    return 0;
}
