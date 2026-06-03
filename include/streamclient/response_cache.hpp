#pragma once
#include <cstddef>
#include <list>
#include <optional>
#include <string>
#include <unordered_map>

namespace streamclient {

class ResponseCache {
public:
    explicit ResponseCache(std::size_t capacity);
    void put(std::string key, std::string value);
    std::optional<std::string> get(const std::string& key);
    std::size_t size() const noexcept;

private:
    using Entry = std::pair<std::string, std::string>;
    std::size_t capacity_;
    std::list<Entry> entries_;
    std::unordered_map<std::string, std::list<Entry>::iterator> index_;
};

}  // namespace streamclient
