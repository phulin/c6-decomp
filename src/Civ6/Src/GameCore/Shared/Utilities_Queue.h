#pragma once

class AutoVariableString;

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Utilities {

template<class T, int InlineNodeCount>
class Queue {
    using NodeArray = ::Types::Vector<T, ::Types::LinearAlloc::DefaultInline<T, InlineNodeCount, 51, 0> >;
    using NodeArrayIterator = typename ::Types::Vector<T, ::Types::LinearAlloc::DefaultInline<T, InlineNodeCount, 51, 0> >::const_iterator;
protected:
    NodeArray m_kNodes;
public:
    // XP2 declaration 0x21dfdf0
    // XP2 declaration 0x21e5dc0
    // XP2 declaration 0x270bbd0
    // XP2 declaration 0x2da6a30
    Queue();
    // XP2 declaration 0x2b596c0
    // XP2 declaration 0x2b59710
    Queue(const T * pkArray, uint uiSize);
    // XP2 declaration 0x270bb00
    // XP2 declaration 0x2a80500
    // XP2 declaration 0x2b8e300
    // XP2 declaration 0x2da1050
    const T * GetAt(uint uiIndex) const;
    // XP2 declaration 0x2a9a1e0
    // XP2 declaration 0x2b925d0
    NodeArrayIterator Find(const T & cmp) const;
    // XP2 declaration 0x2a80530
    // XP2 declaration 0x2b8e330
    bool Contains(const T & cmp) const;
    // XP2 declaration 0x1fe71d0
    // XP2 declaration 0x2036540
    // XP2 declaration 0x2189580
    // XP2 declaration 0x2af4a10
    const T * Front() const;
    // XP2 declaration 0x1fe6ef0
    // XP2 declaration 0x21dfe30
    // XP2 declaration 0x21e5e10
    // XP2 declaration 0x2da3150
    T * Front();
    const T * Back() const;
    // XP2 declaration 0x2702f00
    // XP2 declaration 0x270baf0
    // XP2 declaration 0x27cb440
    // XP2 declaration 0x27eccf0
    uint GetSize() const;
    // XP2 declaration 0x1fe6b90
    // XP2 declaration 0x21dfe20
    // XP2 declaration 0x21e5e00
    // XP2 declaration 0x2704a40
    bool IsEmpty() const;
    // XP2 declaration 0x20e0720
    // XP2 declaration 0x28606c0
    // XP2 declaration 0x2a8a850
    // XP2 declaration 0x2b8f6f0
    NodeArrayIterator Begin() const;
    // XP2 declaration 0x20e0730
    // XP2 declaration 0x28606d0
    // XP2 declaration 0x2a8a860
    // XP2 declaration 0x2b8f700
    NodeArrayIterator End() const;
    // XP2 declaration 0x21a3a70
    // XP2 declaration 0x285f500
    // XP2 declaration 0x2a80190
    // XP2 declaration 0x2b8e2d0
    void Clear();
    // XP2 declaration 0x21dfe90
    // XP2 declaration 0x21e5e70
    // XP2 declaration 0x285f3d0
    // XP2 declaration 0x2bea220
    void PopFront();
    // XP2 declaration 0x2860190
    void PopBack();
    // XP2 declaration 0x2da3170
    void Remove(const T * pkNode);
    // XP2 declaration 0x2a80560
    // XP2 declaration 0x2b8e360
    void RemoveByValue(const T & kValue);
    // XP2 declaration 0x2a80730
    // XP2 declaration 0x2b8e530
    void Remove(const GameCore::Utilities::Queue<T, 4> & kArray);
    // XP2 declaration 0x203b970
    // XP2 declaration 0x21e5df0
    // XP2 declaration 0x285ed30
    // XP2 declaration 0x2da3140
    void PushBack(const T & kNode);
    // XP2 declaration 0x2a806c0
    // XP2 declaration 0x2b8e4c0
    void PushBack(const GameCore::Utilities::Queue<T, 4> & kArray);
    // XP2 declaration 0x285f460
    // XP2 declaration 0x2a805b0
    // XP2 declaration 0x2b8e3b0
    // XP2 declaration 0x2dba400
    void PushFront(const T & kNode);
    // XP2 declaration 0x2a807b0
    // XP2 declaration 0x2b8e5b0
    void PushFront(const GameCore::Utilities::Queue<T, 4> & kArray);
    // XP2 declaration 0x285fea0
    void InsertAt(uint uiLocation, const T & kNode);
    // XP2 declaration 0x2860110
    void RemoveAt(uint uiLocation);
    // XP2 declaration 0x285ff50
    bool Swap(uint uiLocation1, uint uiLocation2);
    // XP2 declaration 0x285fff0
    bool Move(uint uiFromLocation, uint uiToLocation);
    bool operator==(const GameCore::Utilities::Queue<T, 4> &) const;
    // XP2 declaration 0x2a80640
    // XP2 declaration 0x2b8e440
    bool operator!=(const GameCore::Utilities::Queue<T, 4> & rhs) const;
    // XP2 declaration 0x2a8a900
    // XP2 declaration 0x2b8f7a0
    // XP2 declaration 0x2da6ad0
    AutoVariableString toString() const;
};

} // namespace GameCore::Utilities

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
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
T* Queue<T, N>::Front() { return m_kNodes.size() != 0 ? &m_kNodes.front() : nullptr; }

template<class T, int N>
const T* Queue<T, N>::Front() const { return m_kNodes.size() != 0 ? &m_kNodes.front() : nullptr; }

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
    if (N != 4 || static_cast<const void*>(&rhs) != this) {
        uint n = GetSize();
        if (n != rhs.GetSize()) return true;
        for (uint i = 0; i < n; ++i) {
            const T* lhsNode = GetAt(i);
            const T* rhsNode = rhs.GetAt(i);
            if (*lhsNode != *rhsNode) return true;
        }
    }
    return false;
}

// Linux XP2 template Queue.Clear
template<class T, int N>
void Queue<T, N>::Clear() { m_kNodes.clear(); }

// Linux XP2 template Queue.PopFront
template<class T, int N>
void Queue<T, N>::PopFront() {
    auto n = m_kNodes.size();
    if (n > 1) {
        --n;
        for (uint i = 0; i < n; ++i) m_kNodes[i] = std::move(m_kNodes[i + 1]);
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
    uint n = m_kNodes.size();
    if (n > 0) {
        m_kNodes.push_back();
        uint i = n;
        while (i--) m_kNodes[i + 1] = std::move(m_kNodes[i]);
        m_kNodes[0] = node;
    } else {
        m_kNodes.push_back(node);
    }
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
    uint n = m_kNodes.size();
    if (n > 0 && index < n) {
        m_kNodes.push_back();
        uint src = n - 1;
        uint i = n - index;
        while (i--) {
            m_kNodes[src + 1] = std::move(m_kNodes[src]);
            --src;
        }
        m_kNodes[index] = node;
    } else {
        m_kNodes.push_back(node);
    }
}

// Linux XP2 template Queue.RemoveAt
template<class T, int N>
void Queue<T, N>::RemoveAt(uint index) {
    uint n = m_kNodes.size();
    if (!n) return;
    // Even an out-of-bounds index falls through to the final pop.
    if (index < n && n > 1) {
        uint i = n - index - 1;
            while (i--) {
                m_kNodes[index] = std::move(m_kNodes[index + 1]);
                ++index;
            }
    }
    m_kNodes.pop_back();
}

// Linux XP2 RVA 0x2da3170
template<class T, int N>
void Queue<T, N>::Remove(const T* node) {
    uint n = m_kNodes.size();
    if (n > 0) {
        for (uint i = 0; i < n; ++i) {
            if (node == &m_kNodes[i]) {
                --n;
                for (; i < n; ++i) m_kNodes[i] = std::move(m_kNodes[i + 1]);
                m_kNodes.pop_back();
                break;
            }
        }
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

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

// Linux XP2 RVA 0x2a8a8b0
template<class T>
AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::Utilities::Queue<T, 4>& readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

namespace Serialization {

// Linux XP2 RVA 0x2a8a770
template<class T>
IStream& operator>>(IStream& stream, GameCore::Utilities::Queue<T, 4>& queue) {
    queue.Clear();
    unsigned count = 0;
    stream >> count;
    for (unsigned i = 0; i < count; ++i) {
        T value;
        stream >> value;
        queue.PushBack(value);
    }
    return stream;
}

// Linux XP2 RVA 0x2a8a7e0
template<class T>
OStream& operator<<(OStream& stream, const GameCore::Utilities::Queue<T, 4>& queue) {
    stream << queue.GetSize();
    for (auto item = queue.Begin(); item != queue.End(); ++item) stream << *item;
    return stream;
}

} // namespace Serialization
