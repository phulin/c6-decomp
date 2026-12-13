#pragma once

#if 0 // XP2 scaffold
// GameCore::Map::Territory::Builder
namespace GameCore::Map::Territory {
class Builder : public GameCore::Map::Component::IInstance {
public:
    // XP2 declaration 0x2d1a280
    static const GameCore::Map::Territory::Builder & Get();
    // XP2 declaration 0x2d1a2a0
    static const GameCore::Map::Territory::Builder & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1a2c0
    static const GameCore::Map::Territory::Builder & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2d1a2e0
    static GameCore::Map::Territory::Builder & Edit();
    // XP2 declaration 0x2d1a300
    static GameCore::Map::Territory::Builder & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1a320
    static GameCore::Map::Territory::Builder & Edit(GameCore::Map::IInstance & kParent);
protected:
    static uint ms_uiComponentIndex;
public:
    // XP2 declaration 0x2d1a340
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2d1a3b0
    static GameCore::Map::Territory::Builder * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1bf00
    const GameCore::Map::Instance & GetParent() const;
    // XP2 declaration 0x2d1bf30  stock game-access
    GameCore::Map::Instance & EditParent();
    // XP2 declaration 0x2d1a430
    Builder(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1a480
    // XP2 declaration 0x2d1a4c0
    virtual ~Builder();  // virtual slot 0
    // XP2 declaration 0x2d1a4e0  stock conditional
    virtual void Initialize(GameCore::Map::IInstance * pkParent);  // virtual slot 2
    // XP2 declaration 0x2d1a8f0
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x2d1a900
    virtual void Reset();  // virtual slot 4
    // XP2 declaration 0x2d1a910  stock conditional
    void Recalculate();
    // XP2 declaration 0x2d1a940  stock conditional
    void Calculate();
    // No separate body
    GameCore::Pathfinder::Instance * GetPathfinder();
    // XP2 declaration 0x2d1abc0  stock conditional
    void BuildBodiesOfWater();
protected:
    // XP2 declaration 0x2d1b300  stock conditional
    void AddPlotToTerritory(GameCore::Map::Territory::Container * pContainer, GameCore::Map::Territory::Instance * pTerritory, GameCore::PlotCoord kPlotCoord) const;
    // XP2 declaration 0x2d1a770  stock conditional
    int TerritoryValid(GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node, int data, const void * pointer, GameCore::Pathfinder::Instance * finder);
    // XP2 declaration 0x2d1a830  stock conditional
    int JoinTerritory(GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2d1a730  stock conditional
    int PathDest(int iToX, int iToY, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2d1a8b0  stock conditional
    void OnMapGenerationComplete(GameCore::Configuration::MapSourceTypes eSourceType);
    GameCore::Map::Territory::Instance * m_pkBuildTerritory;  // offset 0x18
    GameCore::Pathfinder::Instance * m_pkTerritoryFinder;  // offset 0x20
    GameCore::Message::Handle m_MapGenerationCompleteSignal;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Territory::OceanSplitter
namespace GameCore::Map::Territory {
class OceanSplitter {
private:
    struct MarkData;
    using MarkGrid = Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>;
    using DynamicMarkGrid = Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >;
public:
    // XP2 declaration 0x2d1bfc0  stock conditional
    OceanSplitter(GameCore::Map::Territory::Builder * pBuilder);
    // XP2 declaration 0x2d1cca0
    ~OceanSplitter();
    // XP2 declaration 0x2d1c140  stock conditional
    bool SubdivideLandmassIntoTerritories(int iLandmassID);
private:
    // XP2 declaration 0x2d1d1b0  stock conditional
    uint AppendFloodfillSeedLocationsFromMarkBoundary(uint nStartPosition, uint8 mFirstMark, uint8 mSecondMark, GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark);
    // XP2 declaration 0x2d1d600  stock conditional
    void SetFloodfillSeedLocation(uint nPosition, HEXVec_i hiSeed, GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark);
    // XP2 declaration 0x2d1d660  stock conditional
    uint ExecuteFloodfill(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint nSeedLocations, uint8 mOld);
    // XP2 declaration 0x2d1d390  stock conditional
    uint ExecuteFloodfillWithRange(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint nSeedLocations, int iMaxDistance, uint8 mOld);
    // XP2 declaration 0x2d1db60  stock conditional
    uint FindSingularPoints(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint nSeedLocations, uint8 mOld);
    // XP2 declaration 0x2d1d540  stock conditional
    bool FindMark(HEXVec_i & hOut, const GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark);
    // XP2 declaration 0x2d1da10  stock conditional
    uint CountMark(const GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint mMark);
    // XP2 declaration 0x2d1d160  stock conditional
    void CopyMarkGrid(GameCore::Map::Territory::OceanSplitter::MarkGrid & kDst, GameCore::Map::Territory::OceanSplitter::MarkGrid & kSrc);
    // XP2 declaration 0x2d1d950  stock conditional
    uint ReplaceMark(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mOldMark, uint8 mNewMark);
    // XP2 declaration 0x2d1d820  stock conditional
    void BuildTerritoryFromMark(const GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark, bool bIsSea);
    GameCore::Map::Territory::Builder * m_pBuilder;  // offset 0x0
    GameCore::Map::IInstance * m_pMap;  // offset 0x8
    GameCore::Map::Territory::OceanSplitter::DynamicMarkGrid m_kTerrainGrid;  // offset 0x10
    GameCore::Map::Territory::OceanSplitter::DynamicMarkGrid m_kTempGridA;  // offset 0x38
    GameCore::Map::Territory::OceanSplitter::DynamicMarkGrid m_kTempGridB;  // offset 0x60
    struct FloodFillNode;
    Types::DynamicArray<GameCore::Map::Territory::OceanSplitter::FloodFillNode, Platform::HeapAllocator<0, 0>, false> m_aStack;  // offset 0x88
    Types::DynamicArray<GameCore::Map::Territory::OceanSplitter::FloodFillNode, Platform::HeapAllocator<0, 0>, false> m_aSingularPoints;  // offset 0xa0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Territory::OceanSplitter::FloodFillNode
namespace GameCore::Map::Territory {
struct OceanSplitter::FloodFillNode {
public:
    // XP2 declaration 0x2d1d050
    FloodFillNode();
    HEXVec_i hiPos;  // offset 0x0
    int iDistance;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Territory::OceanSplitter::MarkData
namespace GameCore::Map::Territory {
struct OceanSplitter::MarkData {
public:
    // XP2 declaration 0x2d1cf70
    MarkData();
    // XP2 declaration 0x2d1d090
    MarkData(uint8 m);
    uint8 mMark;  // offset 0x0
};
}
#endif // XP2 scaffold
