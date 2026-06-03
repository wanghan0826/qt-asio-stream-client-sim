#include "streamclient/stream_client.hpp"
#include <chrono>
#include <iostream>

int main() {
    streamclient::EventLoop ui_loop;
    streamclient::StreamClient client(ui_loop);
    bool done = false;
    client.send_prompt("demo", "write a C++ reactor", {
        [](std::string token) { std::cout << token << std::flush; },
        [&](std::string full) { std::cout << "\ncomplete: " << full << "\n"; done = true; },
        [](std::string error) { std::cerr << "error: " << error << "\n"; }
    });
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    while (!done && std::chrono::steady_clock::now() < deadline) {
        ui_loop.run_one();
    }
    client.shutdown();
    return done ? 0 : 1;
}
