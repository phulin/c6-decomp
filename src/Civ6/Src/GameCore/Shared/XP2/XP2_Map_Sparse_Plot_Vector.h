#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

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

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/src/Serialization/ContainerStreams.hpp"

namespace Serialization {

template<class T>
OStream& operator<<(OStream&, const eastl::vector<T>&);
template<class T>
IStream& operator>>(IStream&, eastl::vector<T>&);

} // namespace Serialization

namespace GameCore::Map {

// Implicit special members visit the index, rows and fallback in declaration order.
// Linux XP2 template SparsePlotData.SparsePlotData
// Linux XP2 template SparsePlotData.~SparsePlotData
// Linux XP2 template SparsePlotData.AssignCopy
// Linux XP2 template SparsePlotData.AssignMove

// Linux XP2 template SparsePlotData.toString
// Linux XP2 RVA 0x2ddbca0
// Linux XP2 RVA 0x2ddfde0
template<class T>
AutoVariableString SparsePlotData<T>::toString() const { return {}; }

// Linux XP2 template SparsePlotData.Initialize
// Linux XP2 RVA 0x2dd8cd0
// Linux XP2 RVA 0x2dd8d50
template<class T>
void SparsePlotData<T>::Initialize(int count, const T& empty) {
    m_mapPlotToIndex.assign(static_cast<unsigned>(count), -1);
    m_emptyData = empty;
}

// Linux XP2 template SparsePlotData.Clear
// Linux XP2 RVA 0x2de9b50
template<class T>
void SparsePlotData<T>::Clear() {
    m_mapPlotToIndex.clear();
    m_plotData.clear();
}

// Linux XP2 template SparsePlotData.IsEmpty
// Linux XP2 RVA 0x2de9f70
template<class T>
bool SparsePlotData<T>::IsEmpty() const { return m_mapPlotToIndex.size() == 0; }

// Linux XP2 template SparsePlotData.Size
// Linux XP2 RVA 0x2de9c50
template<class T>
uint SparsePlotData<T>::Size() const { return m_mapPlotToIndex.size(); }

// Linux XP2 template SparsePlotData.IsAllocated
// Linux XP2 RVA 0x2de9f80
template<class T>
bool SparsePlotData<T>::IsAllocated(int index) const {
    return index >= 0 && index < int(m_mapPlotToIndex.size()) && m_mapPlotToIndex[index] != -1;
}

// Linux XP2 template SparsePlotData.Subscript
// Linux XP2 RVA 0x2dd8f10
// Linux XP2 RVA 0x2de9fc0
template<class T>
T& SparsePlotData<T>::operator[](int index) {
    if (index < 0 || index >= int(m_mapPlotToIndex.size())) return m_emptyData;
    if (m_mapPlotToIndex[index] != -1) return m_plotData[m_mapPlotToIndex[index]];
    m_mapPlotToIndex[index] = int(m_plotData.size());
    m_plotData.push_back(m_emptyData);
    return m_plotData.back();
}

// Linux XP2 template SparsePlotData.SubscriptConst
// Linux XP2 RVA 0x2dd91f0
// Linux XP2 RVA 0x2de9c60
template<class T>
const T& SparsePlotData<T>::operator[](int index) const {
    if (m_mapPlotToIndex.size() == 0) return m_emptyData;
    if (index < 0 || index >= int(m_mapPlotToIndex.size())) return m_emptyData;
    if (m_mapPlotToIndex[index] != -1) return m_plotData[m_mapPlotToIndex[index]];
    return m_emptyData;
}

// Linux XP2 template SparsePlotData.Serialize
// Linux XP2 RVA 0x2ddbac0
// Linux XP2 RVA 0x2ddfc00
template<class T>
void SparsePlotData<T>::Serialize(Serialization::OStream& out, const SparsePlotData& data) {
    out << 4;
    out << data.m_emptyData;
    out << data.m_mapPlotToIndex;
    out << data.m_plotData;
}

// Linux XP2 template SparsePlotData.Deserialize
// Linux XP2 RVA 0x2ddb7c0
// Linux XP2 RVA 0x2ddf900
template<class T>
void SparsePlotData<T>::Deserialize(Serialization::IStream& in, SparsePlotData& data) {
    int version;
    in >> version;
    in >> data.m_emptyData;
    in >> data.m_mapPlotToIndex;
    in >> data.m_plotData;
}

} // namespace GameCore::Map

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

// Linux XP2 RVA 0x2ddbc50
template<class T>
AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::Map::SparsePlotData<T>& readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

namespace Serialization {

// Linux XP2 RVA 0x2ddf8f0
template<class T>
IStream& operator>>(IStream& stream, GameCore::Map::SparsePlotData<T>& data) {
    GameCore::Map::SparsePlotData<T>::Deserialize(stream, data);
    return stream;
}

// Linux XP2 RVA 0x2ddfbf0
// Linux XP2 RVA 0x2ddbab0
template<class T>
OStream& operator<<(OStream& stream, const GameCore::Map::SparsePlotData<T>& data) {
    GameCore::Map::SparsePlotData<T>::Serialize(stream, data);
    return stream;
}

} // namespace Serialization
