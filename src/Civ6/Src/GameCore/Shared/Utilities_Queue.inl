#pragma once

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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
    if (array && count) {
        do {
            m_kNodes.push_back(*array++);
        } while (--count);
    }
}

// Linux XP2 template Queue.GetSize
template<class T, int N>
uint Queue<T, N>::GetSize() const { return m_kNodes.size(); }

// Linux XP2 template Queue.IsEmpty
template<class T, int N>
bool Queue<T, N>::IsEmpty() const { return m_kNodes.size() == 0; }

// Linux XP2 template Queue.GetAt
template<class T, int N>
const T* Queue<T, N>::GetAt(uint i) const {
    return i < m_kNodes.size() ? &m_kNodes[i] : nullptr;
}

// Linux XP2 template Queue.Front
template<class T, int N>
T* Queue<T, N>::Front() { { if (m_kNodes.size() != 0) return &m_kNodes.front(); return nullptr; } }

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
    auto it = m_kNodes.begin();
    for (; it != m_kNodes.end(); ++it)
        if (*it == cmp) break;
    return it;
}

// Linux XP2 template Queue.Contains
template<class T, int N>
bool Queue<T, N>::Contains(const T& cmp) const { return Find(cmp) != m_kNodes.end(); }

// Linux XP2 template Queue.operator!=
template<class T, int N>
bool Queue<T, N>::operator!=(const Queue<T, 4>& rhs) const {
    if (N == 4) if (static_cast<const void*>(&rhs) == this) return false;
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
    if (n > 1) {
        for (uint i = 0; i < n - 1; ++i) m_kNodes[i] = std::move(m_kNodes[i + 1]);
        m_kNodes.pop_back();
    } else {
        m_kNodes.clear();
    }
}

// Linux XP2 template Queue.PopBack
template<class T, int N>
void Queue<T, N>::PopBack() {
    if (m_kNodes.size() > 1) m_kNodes.pop_back();
    else m_kNodes.clear();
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
    const auto count = other.m_kNodes.size();
    if (!count) return;
    auto n = m_kNodes.size();
    m_kNodes.resize(n + count);
    for (auto it = other.m_kNodes.begin(); it != other.m_kNodes.end(); ++it)
        m_kNodes[n++] = *it;
}

// Linux XP2 template Queue.PushFrontRange
template<class T, int N>
void Queue<T, N>::PushFront(const Queue<T, 4>& other) {
    const auto count = other.m_kNodes.size();
    if (!count) return;
    const auto n = m_kNodes.size();
    if (n) {
        m_kNodes.resize(count + n);
        for (uint i = n; i-- != 0; )
            m_kNodes[count + i] = std::move(m_kNodes[i]);
    } else {
        m_kNodes.resize(count);
    }
    uint index = 0;
    for (auto it = other.m_kNodes.begin(); it != other.m_kNodes.end(); ++it)
        m_kNodes[index++] = *it;
}

// Linux XP2 template Queue.InsertAt
template<class T, int N>
void Queue<T, N>::InsertAt(uint index, const T& node) {
    const auto n = m_kNodes.size();
    if (!n || index >= n) {
        m_kNodes.push_back(node);
        return;
    }
    m_kNodes.push_back();
    const uint count = n - index;
    for (uint i = count; i; --i)
        m_kNodes[index + i] = std::move(m_kNodes[index + i - 1]);
    m_kNodes[index] = node;
}

// Linux XP2 template Queue.RemoveAt
template<class T, int N>
void Queue<T, N>::RemoveAt(uint index) {
    const auto n = m_kNodes.size();
    if (!n) return;
    // Even an out-of-bounds index falls through to the final pop.
    if (index < n && n > 1) {
        const uint count = n - index - 1;
        for (uint i = count; i; --i)
            m_kNodes[n - 1 - i] = std::move(m_kNodes[n - 1 - i + 1]);
    }
    m_kNodes.pop_back();
}

// Linux XP2 RVA 0x2da3170
template<class T, int N>
void Queue<T, N>::Remove(const T* node) {
    const auto count = m_kNodes.size();
    for (uint i = 0; i < count; ++i) {
        if (&m_kNodes[i] != node) continue;
        for (; i < count - 1; ++i) m_kNodes[i] = std::move(m_kNodes[i + 1]);
        m_kNodes.pop_back();
        break;
    }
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
    for (auto src = other.m_kNodes.begin(); src != other.m_kNodes.end(); ++src)
        for (auto it = m_kNodes.begin(); it != m_kNodes.end(); )
            it = *it == *src ? m_kNodes.erase(it) : it + 1;
}

// Linux XP2 template Queue.Swap
template<class T, int N>
bool Queue<T, N>::Swap(uint from, uint to) {
    const uint size = m_kNodes.size();
    if (from == to || from >= size || to >= size) return false;
    T tmp;
    tmp = std::move(m_kNodes[from]);
    m_kNodes[from] = std::move(m_kNodes[to]);
    m_kNodes[to] = std::move(tmp);
    return true;
}

// Linux XP2 template Queue.Move
template<class T, int N>
bool Queue<T, N>::Move(uint from, uint to) {
    const uint size = m_kNodes.size();
    if (from == to || from >= size || to >= size) return false;
    T tmp;
    tmp = std::move(m_kNodes[from]);
    if (to < from) {
        for (uint i = from; i > to; --i) m_kNodes[i] = std::move(m_kNodes[i - 1]);
    } else {
        for (uint i = from; i < to; ++i) m_kNodes[i] = std::move(m_kNodes[i + 1]);
    }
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
