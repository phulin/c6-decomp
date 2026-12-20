#pragma once

#include "GameCore/Map/SparsePlotData.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/IndexList.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Types/Vector.inl"

namespace Serialization {

template<class T, class A>
OStream& operator<<(OStream&, const Types::Vector<T, A>&);
template<class T, class A>
IStream& operator>>(IStream&, Types::Vector<T, A>&);
template<class T>
OStream& operator<<(OStream&, const eastl::vector<T>&);
template<class T>
IStream& operator>>(IStream&, eastl::vector<T>&);
template<class T, class C, const C& (*F)()>
OStream& operator<<(OStream&, const GameCore::IndexList<T, C, F, void>&);
template<class T, class C, const C& (*F)()>
IStream& operator>>(IStream&, GameCore::IndexList<T, C, F, void>&);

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
    if (index < 0 || index >= int(m_mapPlotToIndex.size())) return m_emptyData;
    const int row = m_mapPlotToIndex[index];
    return row == -1 ? m_emptyData : m_plotData[row];
}

// Linux XP2 template SparsePlotData.Serialize
// Linux XP2 RVA 0x2ddbac0
// Linux XP2 RVA 0x2ddfc00
template<class T>
void SparsePlotData<T>::Serialize(Serialization::OStream& out, const SparsePlotData& data) {
    out << 4 << data.m_emptyData << data.m_mapPlotToIndex << data.m_plotData;
}

// Linux XP2 template SparsePlotData.Deserialize
// Linux XP2 RVA 0x2ddb7c0
// Linux XP2 RVA 0x2ddf900
template<class T>
void SparsePlotData<T>::Deserialize(Serialization::IStream& in, SparsePlotData& data) {
    int version;
    in >> version >> data.m_emptyData >> data.m_mapPlotToIndex >> data.m_plotData;
}

} // namespace GameCore::Map
