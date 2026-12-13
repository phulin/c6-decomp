#pragma once

#if 0 // XP2 scaffold
// GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >
namespace GameCore::Map {
class SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > {
private:
    /* template argument T = GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> */
public:
    // XP2 declaration 0x2ddab90
    SparsePlotData();
    // XP2 declaration 0x2ddba90
    ~SparsePlotData();
    // XP2 declaration 0x2ddbcb0
    GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > & operator=(GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > &&);
    // XP2 declaration 0x2de1f20
    GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > & operator=(const GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > &);
    // XP2 declaration 0x2ddbca0
    AutoVariableString toString() const;
    // XP2 declaration 0x2dd8cd0
    void Initialize(int numEntries, const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & emptyData);
    // No separate body
    void Clear();
    // No separate body
    bool IsEmpty() const;
    // No separate body
    uint Size() const;
    // No separate body
    bool IsAllocated(int) const;
    // XP2 declaration 0x2dd8f10
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & operator[](int index);
    // XP2 declaration 0x2dd91f0
    const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & operator[](int index) const;
    // XP2 declaration 0x2ddbac0
    static void Serialize(Serialization::OStream & kSaveTo, const GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > & kReadFrom);
    // XP2 declaration 0x2ddb7c0
    static void Deserialize(Serialization::IStream & kLoadFrom, GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > & kWriteTo);
private:
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_mapPlotToIndex;  // offset 0x0
    Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1, 0> > m_plotData;  // offset 0x18
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> m_emptyData;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >
namespace GameCore::Map {
class SparsePlotData<eastl::vector<int, eastl::allocator> > {
private:
    /* template argument T = eastl::vector<int, eastl::allocator> */
public:
    // XP2 declaration 0x2ddecd0
    SparsePlotData();
    // XP2 declaration 0x2ddfbd0
    ~SparsePlotData();
    // XP2 declaration 0x2ddfdf0
    GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > & operator=(GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > &&);
    // XP2 declaration 0x2de27c0
    GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > & operator=(const GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > &);
    // XP2 declaration 0x2ddfde0
    AutoVariableString toString() const;
    // XP2 declaration 0x2dd8d50
    void Initialize(int numEntries, const eastl::vector<int, eastl::allocator> & emptyData);
    // XP2 declaration 0x2de9b50
    void Clear();
    // XP2 declaration 0x2de9f70
    bool IsEmpty() const;
    // XP2 declaration 0x2de9c50
    uint Size() const;
    // XP2 declaration 0x2de9f80
    bool IsAllocated(int index) const;
    // XP2 declaration 0x2de9fc0
    eastl::vector<int, eastl::allocator> & operator[](int index);
    // XP2 declaration 0x2de9c60
    const eastl::vector<int, eastl::allocator> & operator[](int index) const;
    // XP2 declaration 0x2ddfc00
    static void Serialize(Serialization::OStream & kSaveTo, const GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > & kReadFrom);
    // XP2 declaration 0x2ddf900
    static void Deserialize(Serialization::IStream & kLoadFrom, GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > & kWriteTo);
private:
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_mapPlotToIndex;  // offset 0x0
    Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1, 0> > m_plotData;  // offset 0x18
    eastl::vector<int, eastl::allocator> m_emptyData;  // offset 0x30
};
}
#endif // XP2 scaffold
