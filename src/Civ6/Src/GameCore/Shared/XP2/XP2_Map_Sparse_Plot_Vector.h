#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map {

template<class T>
class SparsePlotData {
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_mapPlotToIndex;
    ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> > m_plotData;
    T m_emptyData;
public:
    // XP2 declaration 0x2ddbca0
    // XP2 declaration 0x2ddfde0
    AutoVariableString toString() const;
    // XP2 declaration 0x2dd8cd0
    // XP2 declaration 0x2dd8d50
    void Initialize(int numEntries, const T & emptyData);
    // XP2 declaration 0x2de9b50
    void Clear();
    // XP2 declaration 0x2de9f70
    bool IsEmpty() const;
    // XP2 declaration 0x2de9c50
    uint Size() const;
    // XP2 declaration 0x2de9f80
    bool IsAllocated(int index) const;
    // XP2 declaration 0x2dd8f10
    // XP2 declaration 0x2de9fc0
    T & operator[](int index);
    // XP2 declaration 0x2dd91f0
    // XP2 declaration 0x2de9c60
    const T & operator[](int index) const;
    // XP2 declaration 0x2ddbac0
    // XP2 declaration 0x2ddfc00
    static void Serialize(::Serialization::OStream & kSaveTo, const SparsePlotData & kReadFrom);
    // XP2 declaration 0x2ddb7c0
    // XP2 declaration 0x2ddf900
    static void Deserialize(::Serialization::IStream & kLoadFrom, SparsePlotData & kWriteTo);
};

} // namespace GameCore::Map
