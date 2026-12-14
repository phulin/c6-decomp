#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Map {

template<> class SparsePlotData<xp2::Type<"GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>">> {
public:
    // XP2 declaration 0x2dd8cd0
    // DWARF: void Initialize(int numEntries, const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & emptyData);
    void Initialize(int numEntries, const xp2::Type<"GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>"> & emptyData);
    // XP2 declaration 0x2dd8f10
    // DWARF: GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & operator[](int index);
    xp2::Type<"GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>"> & operator[](int index);
    // XP2 declaration 0x2dd91f0
    // DWARF: const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & operator[](int index) const;
    const xp2::Type<"GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>"> & operator[](int index) const;
    // XP2 declaration 0x2ddab90
    SparsePlotData();
    // XP2 declaration 0x2ddb7c0
    // DWARF: static void Deserialize(Serialization::IStream & kLoadFrom, GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > & kWriteTo);
    static void Deserialize(Serialization::IStream & kLoadFrom, SparsePlotData<xp2::Type<"GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>">> & kWriteTo);
    // XP2 declaration 0x2ddba90
    ~SparsePlotData();
    // XP2 declaration 0x2ddbac0
    // DWARF: static void Serialize(Serialization::OStream & kSaveTo, const GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > & kReadFrom);
    static void Serialize(Serialization::OStream & kSaveTo, const SparsePlotData<xp2::Type<"GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>">> & kReadFrom);
    // XP2 declaration 0x2ddbca0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2ddbcb0
    // DWARF: GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > & operator=(GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > &&);
    SparsePlotData<xp2::Type<"GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>">> & operator=(SparsePlotData<xp2::Type<"GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>">> &&);
    // XP2 declaration 0x2de1f20
    // DWARF: GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > & operator=(const GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > &);
    SparsePlotData<xp2::Type<"GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>">> & operator=(const SparsePlotData<xp2::Type<"GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>">> &);
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_mapPlotToIndex;  // 0x0
    xp2::Type<"Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1, 0> >"> m_plotData;  // 0x18
    xp2::Type<"GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>"> m_emptyData;  // 0x30
};

template<> class SparsePlotData<xp2::Type<"eastl::vector<int, eastl::allocator>">> {
public:
    // XP2 declaration 0x2dd8d50
    // DWARF: void Initialize(int numEntries, const eastl::vector<int, eastl::allocator> & emptyData);
    void Initialize(int numEntries, const xp2::Type<"eastl::vector<int, eastl::allocator>"> & emptyData);
    // XP2 declaration 0x2ddecd0
    SparsePlotData();
    // XP2 declaration 0x2ddf900
    // DWARF: static void Deserialize(Serialization::IStream & kLoadFrom, GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > & kWriteTo);
    static void Deserialize(Serialization::IStream & kLoadFrom, SparsePlotData<xp2::Type<"eastl::vector<int, eastl::allocator>">> & kWriteTo);
    // XP2 declaration 0x2ddfbd0
    ~SparsePlotData();
    // XP2 declaration 0x2ddfc00
    // DWARF: static void Serialize(Serialization::OStream & kSaveTo, const GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > & kReadFrom);
    static void Serialize(Serialization::OStream & kSaveTo, const SparsePlotData<xp2::Type<"eastl::vector<int, eastl::allocator>">> & kReadFrom);
    // XP2 declaration 0x2ddfde0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2ddfdf0
    // DWARF: GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > & operator=(GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > &&);
    SparsePlotData<xp2::Type<"eastl::vector<int, eastl::allocator>">> & operator=(SparsePlotData<xp2::Type<"eastl::vector<int, eastl::allocator>">> &&);
    // XP2 declaration 0x2de27c0
    // DWARF: GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > & operator=(const GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > &);
    SparsePlotData<xp2::Type<"eastl::vector<int, eastl::allocator>">> & operator=(const SparsePlotData<xp2::Type<"eastl::vector<int, eastl::allocator>">> &);
    // XP2 declaration 0x2de9b50
    void Clear();
    // XP2 declaration 0x2de9c50
    unsigned int Size() const;
    // XP2 declaration 0x2de9c60
    // DWARF: const eastl::vector<int, eastl::allocator> & operator[](int index) const;
    const xp2::Type<"eastl::vector<int, eastl::allocator>"> & operator[](int index) const;
    // XP2 declaration 0x2de9f70
    bool IsEmpty() const;
    // XP2 declaration 0x2de9f80
    bool IsAllocated(int index) const;
    // XP2 declaration 0x2de9fc0
    // DWARF: eastl::vector<int, eastl::allocator> & operator[](int index);
    xp2::Type<"eastl::vector<int, eastl::allocator>"> & operator[](int index);
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_mapPlotToIndex;  // 0x0
    xp2::Type<"Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1, 0> >"> m_plotData;  // 0x18
    xp2::Type<"eastl::vector<int, eastl::allocator>"> m_emptyData;  // 0x30
};

} // namespace GameCore::Map
