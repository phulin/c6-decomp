#pragma once

#include <algorithm>
#include <cstdint>
#include <span>
#include <vector>

namespace GameCore::Utilities {

// The owners retain their vectors so existing saved queues remain directly observable.
template<class T>
struct Queue {
    using Storage = std::vector<T>;
    static std::uint32_t GetSize(const Storage& rows) { return static_cast<std::uint32_t>(rows.size()); }
    static bool IsEmpty(const Storage& rows) { return rows.empty(); }
    static const T* GetAt(const Storage& rows, std::uint32_t i) {
        return i < rows.size() ? &rows[i] : nullptr;
    }
    static const T* Front(const Storage& rows) { return GetAt(rows, 0); }
    static T* Front(Storage& rows) { return rows.empty() ? nullptr : &rows.front(); }
    static void PushFront(Storage& rows, const T& value) { rows.insert(rows.begin(), value); }
    static void PushBack(Storage& rows, const T& value) { rows.push_back(value); }
    static void PopFront(Storage& rows) {
        if (rows.size() < 2) rows.clear();
        else rows.erase(rows.begin());
    }
    static void Remove(Storage& rows, const T* slot) {
        const auto it = std::ranges::find_if(rows, [slot](const T& item) { return &item == slot; });
        if (it != rows.end()) rows.erase(it);
    }
    static void RemoveByValue(Storage& rows, const T& value) {
        const auto it = std::ranges::find(rows, value);
        if (it != rows.end()) rows.erase(it);
    }
    static void Remove(Storage& rows, std::span<const T> other) {
        for (const auto& value : other) std::erase(rows, value);
    }
};

} // namespace GameCore::Utilities
