#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
