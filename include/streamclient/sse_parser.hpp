#pragma once
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace streamclient {

struct SseEvent {
    std::string event = "message";
    std::string data;
};

class SseParser {
public:
    std::vector<SseEvent> feed(std::string_view chunk);
    std::optional<SseEvent> flush();

private:
    std::string buffer_;
    std::string current_event_ = "message";
    std::string current_data_;
    std::optional<SseEvent> consume_line(std::string_view line);
};

}  // namespace streamclient
