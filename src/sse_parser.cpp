#include "streamclient/sse_parser.hpp"

namespace streamclient {

std::vector<SseEvent> SseParser::feed(std::string_view chunk) {
    buffer_.append(chunk.data(), chunk.size());
    std::vector<SseEvent> events;
    for (;;) {
        auto newline = buffer_.find('\n');
        if (newline == std::string::npos) {
            break;
        }
        std::string line = buffer_.substr(0, newline);
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        buffer_.erase(0, newline + 1);
        auto event = consume_line(line);
        if (event) {
            events.push_back(std::move(*event));
        }
    }
    return events;
}

std::optional<SseEvent> SseParser::flush() {
    if (!buffer_.empty()) {
        consume_line(buffer_);
        buffer_.clear();
    }
    if (!current_data_.empty()) {
        SseEvent event{current_event_, current_data_};
        current_event_ = "message";
        current_data_.clear();
        return event;
    }
    return std::nullopt;
}

std::optional<SseEvent> SseParser::consume_line(std::string_view line) {
    if (line.empty()) {
        if (current_data_.empty()) {
            current_event_ = "message";
            return std::nullopt;
        }
        SseEvent event{current_event_, current_data_};
        current_event_ = "message";
        current_data_.clear();
        return event;
    }
    constexpr std::string_view event_prefix = "event:";
    constexpr std::string_view data_prefix = "data:";
    if (line.substr(0, event_prefix.size()) == event_prefix) {
        current_event_ = std::string(line.substr(event_prefix.size()));
        if (!current_event_.empty() && current_event_.front() == ' ') {
            current_event_.erase(current_event_.begin());
        }
    } else if (line.substr(0, data_prefix.size()) == data_prefix) {
        std::string_view data = line.substr(data_prefix.size());
        if (!data.empty() && data.front() == ' ') {
            data.remove_prefix(1);
        }
        if (!current_data_.empty()) {
            current_data_ += '\n';
        }
        current_data_.append(data.data(), data.size());
    }
    return std::nullopt;
}

}  // namespace streamclient
