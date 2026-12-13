#pragma once

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::CoastalLowland
namespace GameCore::Map::Terrain {
class CoastalLowland : public GameCore::Map::Reflection::CoastalLowLand1 {
public:
    // XP2 declaration 0x2df30a0
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::Desert
namespace GameCore::Map::Terrain {
class Desert {
public:
    // XP2 declaration 0x2df27f0
    Desert();
    // XP2 declaration 0x2df2830
    ~Desert();
    // XP2 declaration 0x2df4910
    Desert(GameCore::Map::Terrain::Desert &&);
    // XP2 declaration 0x2df4a70
    GameCore::Map::Terrain::Desert & operator=(GameCore::Map::Terrain::Desert &&);
    // XP2 declaration 0x2df7d00
    GameCore::Map::Terrain::Desert & operator=(const GameCore::Map::Terrain::Desert &);
    // XP2 declaration 0x2df7dc0
    Desert(const GameCore::Map::Terrain::Desert &);
    // XP2 declaration 0x2df3110
    AutoVariableString toString() const;
    GameCore::NamedDesertTypes m_eDesert;  // offset 0x0
    int m_iTerritory;  // offset 0x4
    uint m_uiDiscoveringCivHash;  // offset 0x8
    String::Basic m_szCustomName;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::MountainRange
namespace GameCore::Map::Terrain {
class MountainRange {
public:
    // XP2 declaration 0x2df2790
    MountainRange();
    // XP2 declaration 0x2df27d0
    ~MountainRange();
    // XP2 declaration 0x2df5e60
    MountainRange(GameCore::Map::Terrain::MountainRange &&);
    // XP2 declaration 0x2df5fc0
    GameCore::Map::Terrain::MountainRange & operator=(GameCore::Map::Terrain::MountainRange &&);
    // XP2 declaration 0x2df8090
    GameCore::Map::Terrain::MountainRange & operator=(const GameCore::Map::Terrain::MountainRange &);
    // XP2 declaration 0x2df8150
    MountainRange(const GameCore::Map::Terrain::MountainRange &);
    // XP2 declaration 0x2df3190
    AutoVariableString toString() const;
    GameCore::NamedMountainTypes m_eMountainRange;  // offset 0x0
    int m_iTerritory;  // offset 0x4
    uint m_uiDiscoveringCivHash;  // offset 0x8
    String::Basic m_szCustomName;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::NamedTerritory
namespace GameCore::Map::Terrain {
class NamedTerritory {
public:
    // XP2 declaration 0x2df2850
    NamedTerritory();
    // XP2 declaration 0x2df2910
    ~NamedTerritory();
    // XP2 declaration 0x2df73b0
    NamedTerritory(GameCore::Map::Terrain::NamedTerritory &&);
    // XP2 declaration 0x2df7510
    GameCore::Map::Terrain::NamedTerritory & operator=(GameCore::Map::Terrain::NamedTerritory &&);
    // XP2 declaration 0x2df8420
    GameCore::Map::Terrain::NamedTerritory & operator=(const GameCore::Map::Terrain::NamedTerritory &);
    // XP2 declaration 0x2df84e0
    NamedTerritory(const GameCore::Map::Terrain::NamedTerritory &);
    // XP2 declaration 0x2df3210
    AutoVariableString toString() const;
    int m_eNamedTerritory;  // offset 0x0
    int m_iTerritory;  // offset 0x4
    uint m_uiDiscoveringCivHash;  // offset 0x8
    String::Basic m_szCustomName;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::CoastalLowlandDataHandler
namespace GameCore::Map::Terrain {
class CoastalLowlandDataHandler : public GameCore::Map::Terrain::CoastalLowlandDataModel {
private:
    using HandlerParentType = GameCore::Map::Instance;
public:
    // XP2 declaration 0x2df1f50
    const GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & GetParent() const;
    // XP2 declaration 0x2df1f70  stock game-access
    GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & EditParent();
    // XP2 declaration 0x2df22f0
    CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, FAutoArchive & kParentArchive);
    // XP2 declaration 0x2defe80
    void ClearCoastalFlooding(const GameCore::Player::CityID kCityID);
    // XP2 declaration 0x2df2660
    GameCore::Map::Terrain::CoastalLowlandList & EditList();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::CoastalLowlandDataModel
namespace GameCore::Map::Terrain {
class CoastalLowlandDataModel {
public:
    // XP2 declaration 0x2817900
    ~CoastalLowlandDataModel();
private:
    using ParentType = GameCore::Map::IInstance;
    using PlotArray = eastl::vector<int, eastl::allocator>;
public:
    // XP2 declaration 0x2dedbd0
    CoastalLowlandDataModel(GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType * pkParent);
    // XP2 declaration 0x2df1ec0
    const GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType & GetParent() const;
    // No separate body
    GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType & EditParent();
private:
    using CityLowlandsEnumerator = std::__1::function<void (GameCore::PlotCoord)>;
public:
    // XP2 declaration 0x2df2700
    const GameCore::Map::Terrain::CoastalLowlandList & GetList() const;
protected:
    // XP2 declaration 0x2dedcd0
    CoastalLowlandDataModel(GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType * pkParent, FAutoArchive & kParentArchive);
private:
    using BuildingTypesArray = eastl::vector<GameCore::BuildingTypes, eastl::allocator>;
protected:
    GameCore::Map::Terrain::CoastalLowlandDataModel::BuildingTypesArray m_aFloodProtectionBuildingTypes;  // offset 0x0
    GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType * m_pkParent;  // offset 0x20
    FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel> m_aCoastalLowlands;  // offset 0x28
};
}
#endif // XP2 scaffold
