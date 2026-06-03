#include "streamclient/response_cache.hpp"
#include <stdexcept>

namespace streamclient {

ResponseCache::ResponseCache(std::size_t capacity) : capacity_(capacity) {
    if (capacity == 0) {
        throw std::invalid_argument("cache capacity must be positive");
    }
}

void ResponseCache::put(std::string key, std::string value) {
    auto found = index_.find(key);
    if (found != index_.end()) {
        found->second->second = std::move(value);
        entries_.splice(entries_.begin(), entries_, found->second);
        return;
    }
    entries_.emplace_front(std::move(key), std::move(value));
    index_[entries_.front().first] = entries_.begin();
    while (entries_.size() > capacity_) {
        index_.erase(entries_.back().first);
        entries_.pop_back();
    }
}

std::optional<std::string> ResponseCache::get(const std::string& key) {
    auto found = index_.find(key);
    if (found == index_.end()) {
        return std::nullopt;
    }
    entries_.splice(entries_.begin(), entries_, found->second);
    return found->second->second;
}

std::size_t ResponseCache::size() const noexcept { return entries_.size(); }

}  // namespace streamclient
