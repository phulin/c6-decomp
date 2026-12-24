#pragma once

// The HavokScript behavior that decides random draws in the map scripts:
// table.sort's order for equal elements, and the pairs() order of a table
// with integer keys. Both follow the pinned Linux executable. Sort is
// 0x3bcea1e with its recursive part at 0x3bceb7e.

#include <algorithm>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace Host::Scripting::Maps {

// A Lua error. Generation stops, as it does when GenerateMap() raises one.
struct ScriptError {
    const char* message;
};

namespace detail {

template<class T, class Less>
void SortRange(std::vector<T>& values, int low, int high, Less& less) {
    const auto at = [&values](int index) -> T& { return values[std::size_t(index)]; };
    while (low < high) {
        if (less(at(high), at(low))) std::swap(at(low), at(high));
        if (high - low == 1) break;
        // The library halves one-based positions.
        const int middle = (low + high + 2) / 2 - 1;
        if (less(at(low), at(middle))) {
            if (!less(at(middle), at(high))) std::swap(at(middle), at(high));
        } else {
            std::swap(at(low), at(middle));
        }
        if (high - low == 2) break;
        const T pivot = at(middle);
        int left = low + 1;
        int right = high - 1;
        do {
            while (less(at(left), pivot))
                if (++left > high) throw ScriptError{"invalid order function for sorting"};
            while (less(pivot, at(right)))
                if (--right < low) throw ScriptError{"invalid order function for sorting"};
            if (left <= right) {
                if (left != right) std::swap(at(left), at(right));
                ++left;
                --right;
            }
        } while (left <= right);
        SortRange(values, low, right, less);
        low = left;
    }
}

} // namespace detail

// table.sort(values, less)
template<class T, class Less>
void Sort(std::vector<T>& values, Less less) {
    detail::SortRange(values, 0, int(values.size()) - 1, less);
}

// The keys of a table that starts as {} and only gains integer keys, in
// pairs() order: the array part ascending, then the hash slots ascending.
class IntegerKeys {
public:
    void Insert(int key) {
        if (key >= 1 && key <= int(array_.size())) {
            array_[std::size_t(key - 1)] = true;
            return;
        }
        if (std::find(nodes_.begin(), nodes_.end(), key) != nodes_.end()) return;
        if (nodes_.empty()) return Grow(key);

        const std::size_t home = Home(key);
        if (!nodes_[home]) {
            nodes_[home] = key;
            return;
        }
        while (free_ > 0 && nodes_[free_ - 1]) --free_;
        if (free_ == 0) return Grow(key);
        --free_;
        if (Home(*nodes_[home]) != home) {
            // The occupant is away from home, so it moves.
            nodes_[free_] = nodes_[home];
            nodes_[home] = key;
        } else {
            nodes_[free_] = key;
        }
    }

    std::vector<int> InOrder() const {
        std::vector<int> keys;
        for (std::size_t i = 0; i < array_.size(); ++i)
            if (array_[i]) keys.push_back(int(i) + 1);
        for (const auto& node : nodes_)
            if (node) keys.push_back(*node);
        return keys;
    }

private:
    std::size_t Home(int key) const { return unsigned(key) & (nodes_.size() - 1); }

    void Grow(int key) {
        std::vector<int> keys = InOrder();
        keys.push_back(key);
        // The largest power of two with more than half its slots in use.
        std::size_t arraySize = 0;
        std::size_t arrayKeys = 0;
        for (std::size_t size = 1; size / 2 < keys.size(); size *= 2) {
            const auto used = std::size_t(std::count_if(keys.begin(), keys.end(),
                [size](int k) { return k >= 1 && std::size_t(k) <= size; }));
            if (used > size / 2) {
                arraySize = size;
                arrayKeys = used;
            }
        }
        const std::vector<std::optional<int>> old = std::move(nodes_);
        std::size_t slots = keys.size() == arrayKeys ? 0 : 1;
        while (slots != 0 && slots < keys.size() - arrayKeys) slots *= 2;
        array_.resize(arraySize);
        nodes_.assign(slots, std::nullopt);
        free_ = slots;
        for (std::size_t i = old.size(); i-- > 0;)
            if (old[i]) Insert(*old[i]);
        Insert(key);
    }

    std::vector<bool> array_;
    std::vector<std::optional<int>> nodes_;
    std::size_t free_ = 0;
};

} // namespace Host::Scripting::Maps
