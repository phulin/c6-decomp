#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"
#include "GameCore/Definition/collections.hpp"
#include "GameCore/Definitions/functions.hpp"
#include "GameCore/index_list.hpp"

#include <EASTL/vector.h>
#include <vector>

namespace GameCore::Map {

using PlotYieldList = IndexList<int, Definition::YieldCollection, &Definitions::GetYieldDefinitions>;

template<> class SparsePlotData<PlotYieldList> {
public:
    void Initialize(int numEntries, const PlotYieldList & emptyData);
    PlotYieldList & operator[](int index);
    const PlotYieldList & operator[](int index) const;
    SparsePlotData();
    // XP2 declaration 0x2ddb7c0
    // DWARF: static void Deserialize(Serialization::IStream & kLoadFrom, GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > & kWriteTo);
    static void Deserialize(Serialization::IStream & kLoadFrom, SparsePlotData<PlotYieldList> & kWriteTo);
    ~SparsePlotData();
    // XP2 declaration 0x2ddbac0
    // DWARF: static void Serialize(Serialization::OStream & kSaveTo, const GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > & kReadFrom);
    static void Serialize(Serialization::OStream & kSaveTo, const SparsePlotData<PlotYieldList> & kReadFrom);
    AutoVariableString toString() const;
    SparsePlotData& operator=(SparsePlotData&&);
    SparsePlotData& operator=(const SparsePlotData&);
private:
    std::vector<int> m_mapPlotToIndex;  // 0x0
    std::vector<PlotYieldList> m_plotData;  // 0x18
    PlotYieldList m_emptyData;  // 0x30
};

template<> class SparsePlotData<eastl::vector<int>> {
public:
    void Initialize(int numEntries, const eastl::vector<int> & emptyData);
    SparsePlotData();
    // XP2 declaration 0x2ddf900
    // DWARF: static void Deserialize(Serialization::IStream & kLoadFrom, GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > & kWriteTo);
    static void Deserialize(Serialization::IStream & kLoadFrom, SparsePlotData<eastl::vector<int>> & kWriteTo);
    ~SparsePlotData();
    // XP2 declaration 0x2ddfc00
    // DWARF: static void Serialize(Serialization::OStream & kSaveTo, const GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > & kReadFrom);
    static void Serialize(Serialization::OStream & kSaveTo, const SparsePlotData<eastl::vector<int>> & kReadFrom);
    AutoVariableString toString() const;
    SparsePlotData& operator=(SparsePlotData&&);
    SparsePlotData& operator=(const SparsePlotData&);
    void Clear();
    unsigned int Size() const;
    const eastl::vector<int> & operator[](int index) const;
    bool IsEmpty() const;
    bool IsAllocated(int index) const;
    eastl::vector<int> & operator[](int index);
private:
    std::vector<int> m_mapPlotToIndex;  // 0x0
    std::vector<eastl::vector<int>> m_plotData;  // 0x18
    eastl::vector<int> m_emptyData;  // 0x30
};

} // namespace GameCore::Map
