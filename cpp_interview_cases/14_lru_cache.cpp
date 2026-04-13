#include <iostream>
#include <list>
#include <optional>
#include <string>
#include <unordered_map>

class LruCache {
public:
    explicit LruCache(std::size_t capacity) : capacity_(capacity) {}

    void put(int key, std::string value) {
        auto it = map_.find(key);
        if (it != map_.end()) {
            it->second->second = std::move(value);
            touch(it->second);
            return;
        }

        items_.push_front({key, std::move(value)});
        map_[key] = items_.begin();
        if (items_.size() > capacity_) {
            map_.erase(items_.back().first);
            items_.pop_back();
        }
    }

    std::optional<std::string> get(int key) {
        auto it = map_.find(key);
        if (it == map_.end()) {
            return std::nullopt;
        }
        touch(it->second);
        return it->second->second;
    }

private:
    using Item = std::pair<int, std::string>;
    using Iter = std::list<Item>::iterator;

    void touch(Iter it) {
        items_.splice(items_.begin(), items_, it);
    }

    std::size_t capacity_;
    std::list<Item> items_;
    std::unordered_map<int, Iter> map_;
};

int main() {
    LruCache cache(2);
    cache.put(1, "token-A");
    cache.put(2, "token-B");
    (void)cache.get(1); // key 1 becomes recently used
    cache.put(3, "token-C"); // key 2 is evicted

    std::cout << "key1 hit=" << cache.get(1).value_or("miss") << '\n';
    std::cout << "key2 hit=" << cache.get(2).value_or("miss") << '\n';
    std::cout << "key3 hit=" << cache.get(3).value_or("miss") << '\n';
}

