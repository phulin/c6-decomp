#pragma once

#if 0 // XP2 scaffold
// GameCore::Map::Reflection::CoastalLowLand1
namespace GameCore::Map::Reflection {
struct CoastalLowLand1 {
public:
    GameCore::CoastalLowlandTypes m_eLowland;  // offset 0x0
    int m_iPlotIndex;  // offset 0x4
    GameCore::TerrainTypes m_eStartingTerrain;  // offset 0x8
    GameCore::Map::Reflection::RiverInfo1 m_kStartingRiverInfo;  // offset 0xc
    bool m_bFlooded;  // offset 0x1a
    bool m_bSubmerged;  // offset 0x1b
    bool m_bProtected;  // offset 0x1c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Reflection::CoastalLowLandProtection1
namespace GameCore::Map::Reflection {
struct CoastalLowLandProtection1 {
public:
    GameCore::Player::CityID m_kCity;  // offset 0x0
    GameCore::DefinitionTypes::TypeHash m_eObjectKind;  // offset 0x8
    GameCore::HashID m_eObjectType;  // offset 0xc
    int m_iPercentComplete;  // offset 0x10
    GameCore::PlotCoord m_kLocation;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Reflection::Constants1
namespace GameCore::Map::Reflection {
struct Constants1 {
public:
    int m_iGridWidth;  // offset 0x0
    int m_iGridHeight;  // offset 0x4
    int m_iGridSize;  // offset 0x8
    int m_iTopLatitude;  // offset 0xc
    int m_iBottomLatitude;  // offset 0x10
    GameCore::MapSizeTypes m_eMapSizeType;  // offset 0x14
    bool m_bWrapX;  // offset 0x18
    bool m_bWrapY;  // offset 0x19
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Reflection::Counts1
namespace GameCore::Map::Reflection {
struct Counts1 {
public:
    int m_iLandPlots;  // offset 0x0
    int m_iOwnedPlots;  // offset 0x4
    int m_iNaturalWonderCount;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Reflection::Resources1
namespace GameCore::Map::Reflection {
struct Resources1 {
public:
    // XP2 declaration 0x27c40b0
    Resources1();
    // XP2 declaration 0x27c4150
    ~Resources1();
    GameCore::Containers::IntVector m_aiResourceCount;  // offset 0x0
    GameCore::Containers::IntVector m_aiLandResourceCount;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Reflection::RiverFlood1
namespace GameCore::Map::Reflection {
struct RiverFlood1 {
public:
    int m_iTurn;  // offset 0x0
    int m_iDuration;  // offset 0x4
    GameCore::RandomEventSeverityTypes m_eSeverity;  // offset 0x8
    bool m_bMitigated;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Reflection::RiverInfo1
namespace GameCore::Map::Reflection {
struct RiverInfo1 {
public:
    char m_eRiverEFlowDirection;  // offset 0x0
    char m_eRiverSEFlowDirection;  // offset 0x1
    char m_eRiverSWFlowDirection;  // offset 0x2
    char m_eRiverWFlowDirection;  // offset 0x3
    char m_eRiverNWFlowDirection;  // offset 0x4
    char m_eRiverNEFlowDirection;  // offset 0x5
    char m_iRiverCrossingCount;  // offset 0x6
    char m_cRiverCrossing;  // offset 0x7
    bool m_bWOfRiver;  // offset 0x8
    bool m_bNWOfRiver;  // offset 0x9
    bool m_bNEOfRiver;  // offset 0xa
    bool m_bEOfRiver;  // offset 0xb
    bool m_bSEOfRiver;  // offset 0xc
    bool m_bSWOfRiver;  // offset 0xd
};
}
#endif // XP2 scaffold
