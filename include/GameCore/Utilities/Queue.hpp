#pragma once

#include <algorithm>
#include <cstdint>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace GameCore::Utilities {

template<class T, unsigned InlineCount = 4>
// Linux XP2 template Queue.operator=
// Linux XP2 template Queue.~Queue
struct Queue {
    using Storage = std::vector<T>;
    Storage nodes;

    // Linux XP2 template Queue.Queue
    Queue() = default;
    // Linux XP2 template Queue.QueueRange
    Queue(const T* source, std::uint32_t count) {
        for (std::uint32_t i = 0; i < count; ++i) nodes.push_back(source[i]);
    }

    // Linux XP2 template Queue.GetSize
    std::uint32_t GetSize() const { return GetSize(nodes); }
    // Linux XP2 template Queue.IsEmpty
    bool IsEmpty() const { return IsEmpty(nodes); }
    // Linux XP2 template Queue.GetAt
    const T* GetAt(std::uint32_t i) const { return GetAt(nodes, i); }
    // Linux XP2 template Queue.Front
    T* Front() { return Front(nodes); }
    const T* Front() const { return Front(nodes); }
    // Linux XP2 template Queue.Begin
    auto Begin() const { return nodes.begin(); }
    // Linux XP2 template Queue.End
    auto End() const { return nodes.end(); }
    // Linux XP2 template Queue.Find
    auto Find(const T& value) const { return std::find(Begin(), End(), value); }
    // Linux XP2 template Queue.Contains
    bool Contains(const T& value) const { return Find(value) != End(); }
    // Linux XP2 template Queue.operator!=
    bool operator!=(const Queue& other) const { return nodes != other.nodes; }
    // Linux XP2 template Queue.Clear
    void Clear() { nodes.clear(); }
    // Linux XP2 template Queue.PopFront
    void PopFront() { PopFront(nodes); }
    // Linux XP2 template Queue.PopBack
    void PopBack() {
        if (nodes.size() < 2) nodes.clear();
        else nodes.pop_back();
    }
    // Linux XP2 template Queue.PushBack
    void PushBack(const T& value) { PushBack(nodes, value); }
    // Linux XP2 template Queue.PushFront
    void PushFront(const T& value) { InsertAt(0, value); }
    // Linux XP2 template Queue.PushBackRange
    void PushBack(const Queue& other) { nodes.insert(nodes.end(), other.Begin(), other.End()); }
    // Linux XP2 template Queue.PushFrontRange
    void PushFront(const Queue& other) { nodes.insert(nodes.begin(), other.Begin(), other.End()); }
    // Linux XP2 template Queue.InsertAt
    void InsertAt(std::uint32_t index, const T& value) {
        if (index >= nodes.size()) return PushBack(value);
        nodes.emplace_back();
        std::move_backward(nodes.begin() + index, nodes.end() - 1, nodes.end());
        nodes[index] = value;
    }
    void Remove(const T* slot) { Remove(nodes, slot); }
    void Remove(const Queue& other) { Remove(nodes, std::span<const T>(other.nodes)); }
    void RemoveByValue(const T& value) { RemoveByValue(nodes, value); }
    // Linux XP2 template Queue.RemoveAt
    void RemoveAt(std::uint32_t index) {
        if (nodes.empty()) return;
        // The unsigned size-index guard skips the shift for an invalid position,
        // but still jumps to pop_back (0x2860110).
        if (index >= nodes.size()) nodes.pop_back();
        else nodes.erase(nodes.begin() + index);
    }
    // Linux XP2 template Queue.Swap
    bool Swap(std::uint32_t from, std::uint32_t to) {
        if (from == to || from >= nodes.size() || to >= nodes.size()) return false;
        T tmp{};
        tmp = std::move(nodes[from]);
        nodes[from] = std::move(nodes[to]);
        nodes[to] = std::move(tmp);
        return true;
    }
    // Linux XP2 template Queue.Move
    bool Move(std::uint32_t from, std::uint32_t to) {
        if (from == to || from >= nodes.size() || to >= nodes.size()) return false;
        T tmp{};
        tmp = std::move(nodes[from]);
        if (to < from)
            std::move_backward(nodes.begin() + to, nodes.begin() + from, nodes.begin() + from + 1);
        else
            std::move(nodes.begin() + from + 1, nodes.begin() + to + 1, nodes.begin() + from);
        nodes[to] = std::move(tmp);
        return true;
    }
    // Linux XP2 template Queue.toString
    std::string toString(auto format) const {
        std::string result = "{";
        for (auto it = Begin(); it != End(); ++it) {
            if (it != Begin()) result += ", ";
            result += "(" + format(*it) + ")";
        }
        return result + "}";
    }

    // Adapters for saved queues already owned by other components.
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
