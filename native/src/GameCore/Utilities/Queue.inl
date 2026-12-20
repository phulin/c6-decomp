#pragma once

#include "GameCore/Utilities/Queue.hpp"
#include "AutoVariableString.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.inl"
#include <algorithm>
#include <utility>

namespace GameCore::Utilities {

// Linux XP2 template Queue.operator=
// Linux XP2 template Queue.~Queue
// Implicit assignment and destruction delegate to NodeArray.

// Linux XP2 template Queue.Queue
template<class T, int N>
Queue<T, N>::Queue() = default;

// Linux XP2 template Queue.QueueRange
template<class T, int N>
Queue<T, N>::Queue(const T* array, uint count) {
    if (!array) return;
    for (uint i = 0; i < count; ++i) m_kNodes.push_back(array[i]);
}

// Linux XP2 template Queue.GetSize
template<class T, int N>
uint Queue<T, N>::GetSize() const { return m_kNodes.size(); }

// Linux XP2 template Queue.IsEmpty
template<class T, int N>
bool Queue<T, N>::IsEmpty() const { return m_kNodes.empty(); }

// Linux XP2 template Queue.GetAt
template<class T, int N>
const T* Queue<T, N>::GetAt(uint i) const {
    return i < m_kNodes.size() ? &m_kNodes[i] : nullptr;
}

// Linux XP2 template Queue.Front
template<class T, int N>
T* Queue<T, N>::Front() { return m_kNodes.size() == 0 ? nullptr : &m_kNodes.front(); }

template<class T, int N>
const T* Queue<T, N>::Front() const { return m_kNodes.size() == 0 ? nullptr : &m_kNodes.front(); }

// Linux XP2 template Queue.Begin
template<class T, int N>
typename Queue<T, N>::NodeArrayIterator Queue<T, N>::Begin() const { return m_kNodes.begin(); }

// Linux XP2 template Queue.End
template<class T, int N>
typename Queue<T, N>::NodeArrayIterator Queue<T, N>::End() const { return m_kNodes.end(); }

// Linux XP2 template Queue.Find
template<class T, int N>
typename Queue<T, N>::NodeArrayIterator Queue<T, N>::Find(const T& cmp) const {
    return std::find(m_kNodes.begin(), m_kNodes.end(), cmp);
}

// Linux XP2 template Queue.Contains
template<class T, int N>
bool Queue<T, N>::Contains(const T& cmp) const { return Find(cmp) != m_kNodes.end(); }

// Linux XP2 template Queue.operator!=
template<class T, int N>
bool Queue<T, N>::operator!=(const Queue<T, 4>& rhs) const {
    if constexpr (N == 4) if (this == &rhs) return false;
    if (GetSize() != rhs.GetSize()) return true;
    for (uint i = 0; i < GetSize(); ++i)
        if (*GetAt(i) != *rhs.GetAt(i)) return true;
    return false;
}

// Linux XP2 template Queue.Clear
template<class T, int N>
void Queue<T, N>::Clear() { m_kNodes.clear(); }

// Linux XP2 template Queue.PopFront
template<class T, int N>
void Queue<T, N>::PopFront() {
    const auto n = m_kNodes.size();
    if (n < 2) return m_kNodes.clear();
    for (uint i = 1; i < n; ++i) m_kNodes[i - 1] = std::move(m_kNodes[i]);
    m_kNodes.pop_back();
}

// Linux XP2 template Queue.PopBack
template<class T, int N>
void Queue<T, N>::PopBack() {
    if (m_kNodes.size() < 2) m_kNodes.clear();
    else m_kNodes.pop_back();
}

// Linux XP2 template Queue.PushBack
template<class T, int N>
void Queue<T, N>::PushBack(const T& node) { m_kNodes.push_back(node); }

// Linux XP2 template Queue.PushFront
template<class T, int N>
void Queue<T, N>::PushFront(const T& node) {
    const auto n = m_kNodes.size();
    if (!n) {
        m_kNodes.push_back(node);
        return;
    }
    m_kNodes.push_back();
    for (uint i = n; i; --i) m_kNodes[i] = std::move(m_kNodes[i - 1]);
    m_kNodes[0] = node;
}

// Linux XP2 template Queue.PushBackRange
template<class T, int N>
void Queue<T, N>::PushBack(const Queue<T, 4>& other) {
    const auto count = other.GetSize();
    if (!count) return;
    const auto n = m_kNodes.size();
    m_kNodes.resize(n + count);
    for (uint i = 0; i < count; ++i) m_kNodes[n + i] = other.Begin()[i];
}

// Linux XP2 template Queue.PushFrontRange
template<class T, int N>
void Queue<T, N>::PushFront(const Queue<T, 4>& other) {
    const auto count = other.GetSize();
    if (!count) return;
    const auto n = m_kNodes.size();
    m_kNodes.resize(n + count);
    for (uint i = n; i; --i) m_kNodes[i + count - 1] = std::move(m_kNodes[i - 1]);
    for (uint i = 0; i < count; ++i) m_kNodes[i] = other.Begin()[i];
}

// Linux XP2 template Queue.InsertAt
template<class T, int N>
void Queue<T, N>::InsertAt(uint index, const T& node) {
    const auto n = m_kNodes.size();
    if (index >= n) {
        m_kNodes.push_back(node);
        return;
    }
    m_kNodes.push_back();
    for (uint i = n; i > index; --i) m_kNodes[i] = std::move(m_kNodes[i - 1]);
    m_kNodes[index] = node;
}

// Linux XP2 template Queue.RemoveAt
template<class T, int N>
void Queue<T, N>::RemoveAt(uint index) {
    const auto n = m_kNodes.size();
    if (!n) return;
    // Even an out-of-bounds index falls through to the final pop.
    for (uint i = index; i < n - 1; ++i) m_kNodes[i] = std::move(m_kNodes[i + 1]);
    m_kNodes.pop_back();
}

// Linux XP2 RVA 0x2da3170
template<class T, int N>
void Queue<T, N>::Remove(const T* node) {
    for (uint i = 0; i < m_kNodes.size(); ++i)
        if (&m_kNodes[i] == node) return RemoveAt(i);
}

// Linux XP2 RVA 0x2a80560
// Linux XP2 RVA 0x2b8e360
template<class T, int N>
void Queue<T, N>::RemoveByValue(const T& value) {
    for (auto it = m_kNodes.begin(); it != m_kNodes.end(); ++it) {
        if (*it == value) {
            m_kNodes.erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x2a80730
// Linux XP2 RVA 0x2b8e530
template<class T, int N>
void Queue<T, N>::Remove(const Queue<T, 4>& other) {
    for (auto src = other.Begin(); src != other.End(); ++src)
        for (auto it = m_kNodes.begin(); it != m_kNodes.end(); )
            it = *it == *src ? m_kNodes.erase(it) : it + 1;
}

// Linux XP2 template Queue.Swap
template<class T, int N>
bool Queue<T, N>::Swap(uint from, uint to) {
    if (from == to || from >= GetSize() || to >= GetSize()) return false;
    T tmp;
    tmp = std::move(m_kNodes[from]);
    m_kNodes[from] = std::move(m_kNodes[to]);
    m_kNodes[to] = std::move(tmp);
    return true;
}

// Linux XP2 template Queue.Move
template<class T, int N>
bool Queue<T, N>::Move(uint from, uint to) {
    if (from == to || from >= GetSize() || to >= GetSize()) return false;
    T tmp;
    tmp = std::move(m_kNodes[from]);
    for (uint i = from; i < to; ++i) m_kNodes[i] = std::move(m_kNodes[i + 1]);
    for (uint i = from; i > to; --i) m_kNodes[i] = std::move(m_kNodes[i - 1]);
    m_kNodes[to] = std::move(tmp);
    return true;
}

// Linux XP2 template Queue.toString
template<class T, int N>
AutoVariableString Queue<T, N>::toString() const {
    AutoVariableString result;
    result += "{";
    for (auto it = Begin(); it != End(); ++it) {
        if (it != Begin()) result += ", ";
        result += "(";
        result << *it;
        result += ")";
    }
    result += "}";
    return result;
}

} // namespace GameCore::Utilities
