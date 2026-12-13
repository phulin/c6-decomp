#pragma once

#if 0 // XP2 scaffold
// GameCore::Map::Plot::Reflection::CacheVariants1
namespace GameCore::Map::Plot::Reflection {
struct CacheVariants1 {
public:
    bool m_bValidFoundLocation : 1;  // offset 0x0
    bool m_bChokepoint : 1;  // offset 0x0
    bool m_bWorkedOverride : 1;  // offset 0x0
    char m_cWorkerCount;  // offset 0x1
    char m_iMovementCost;  // offset 0x2
    char m_iDefenseModifier;  // offset 0x3
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Plot::Reflection::CityAttributes1
namespace GameCore::Map::Plot::Reflection {
struct CityAttributes1 {
public:
    GameCore::Player::ComponentID::IDType m_idWorkingCity;  // offset 0x0
    GameCore::Player::ComponentID::IDType m_idOwningCity;  // offset 0x4
    GameCore::Player::ComponentID::IDType m_idDistrict;  // offset 0x8
    GameCore::Map::Plot::ValidDomainsType m_validDomains;  // offset 0xc
    uint32 m_uiPlotYieldEffect;  // offset 0x10
    GameCore::Map::Plot::PackedPlayerType m_ePlayer;  // offset 0x14
    GameCore::Map::Plot::PackedBuildingType m_eWonderType;  // offset 0x16
    // XP2 declaration 0x27f8c50
    bool IsValid() const;
    // No separate body
    GameCore::PlayerTypes GetPlayer() const;
    // No separate body
    GameCore::BuildingTypes GetWonderType() const;
    // No separate body
    GameCore::Player::CityID GetWorkingCity() const;
    // No separate body
    GameCore::Player::CityID GetOwningCity() const;
    // No separate body
    GameCore::Player::DistrictID GetDistrict() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Plot::Reflection::Constants1
namespace GameCore::Map::Plot::Reflection {
struct Constants1 {
public:
    short m_iX;  // offset 0x0
    short m_iY;  // offset 0x2
    GameCore::Map::Plot::PackedTerrainType m_eTerrainType;  // offset 0x4
    GameCore::ContinentTypes m_eContinentType;  // offset 0x8
    char m_eRiverEFlowDirection;  // offset 0xc
    char m_eRiverSEFlowDirection;  // offset 0xd
    char m_eRiverSWFlowDirection;  // offset 0xe
    char m_iRiverCrossingCount;  // offset 0xf
    char m_cRiverCrossing;  // offset 0x10
    char m_cCliffCrossing;  // offset 0x11
    bool m_bHills : 1;  // offset 0x12
    bool m_bRoughFeature : 1;  // offset 0x12
    bool m_bIsAdjacentToLand : 1;  // offset 0x12
    bool m_bIsImpassable : 1;  // offset 0x12
    bool m_bNEOfRiver : 1;  // offset 0x12
    bool m_bWOfRiver : 1;  // offset 0x12
    bool m_bNWOfRiver : 1;  // offset 0x12
    bool m_bNEOfCliff : 1;  // offset 0x12
    bool m_bWOfCliff : 1;  // offset 0x13
    bool m_bNWOfCliff : 1;  // offset 0x13
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Plot::Reflection::TerrainVis1
namespace GameCore::Map::Plot::Reflection {
struct TerrainVis1 {
public:
    short m_iX;  // offset 0x0
    short m_iY;  // offset 0x2
    int16 m_eTerrainType;  // offset 0x4
    int16 m_eFeatureType;  // offset 0x6
    uint16 m_uiFeatureLayoutIndex;  // offset 0x8
    GameCore::ContinentTypes m_eContinentType;  // offset 0xc
    int16 m_eResourceType;  // offset 0x10
    uint16 m_iResourceNum;  // offset 0x12
    char m_iMovementCost;  // offset 0x14
    char m_iDefenseModifier;  // offset 0x15
    int16 m_eImprovementType;  // offset 0x16
    GameCore::Map::Plot::PackedDistrictType m_eDistrictType;  // offset 0x18
    GameCore::Map::Plot::PackedBuildingType m_eWonderType;  // offset 0x1a
    char m_eRouteType;  // offset 0x1c
    char m_eRiverEFlowDirection;  // offset 0x1d
    char m_eRiverSEFlowDirection;  // offset 0x1e
    char m_eRiverSWFlowDirection;  // offset 0x1f
    char m_iRiverCrossingCount;  // offset 0x20
    char m_cRiverCrossing;  // offset 0x21
    bool m_bImprovementPillaged : 1;  // offset 0x22
    bool m_bRoutePillaged : 1;  // offset 0x22
    bool m_bHills : 1;  // offset 0x22
    bool m_bNEOfRiver : 1;  // offset 0x22
    bool m_bWOfRiver : 1;  // offset 0x22
    bool m_bNWOfRiver : 1;  // offset 0x22
    bool m_bNEOfCliff : 1;  // offset 0x22
    bool m_bWOfCliff : 1;  // offset 0x22
    bool m_bNWOfCliff : 1;  // offset 0x23
    bool m_bRoughFeature : 1;  // offset 0x23
    bool m_bIsAdjacentToLand : 1;  // offset 0x23
    bool m_bIsImpassable : 1;  // offset 0x23
    bool m_bFeatureAdded : 1;  // offset 0x23
    bool m_bIsFeatureVolatile : 1;  // offset 0x23
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Plot::Reflection::Variants1
namespace GameCore::Map::Plot::Reflection {
struct Variants1 {
public:
    GameCore::Map::Plot::PackedFeatureType m_eFeatureType;  // offset 0x0
    uint16 m_uiFeatureLayoutIndex;  // offset 0x2
    GameCore::Map::Plot::PackedResourceType m_eResourceType;  // offset 0x4
    uint16 m_iResourceNum;  // offset 0x6
    GameCore::Map::Plot::PackedImprovementType m_eImprovementType;  // offset 0x8
    GameCore::Map::Plot::PackedPlayerType m_eImprovementOwner;  // offset 0xa
    GameCore::Map::Plot::PackedRouteType m_eRouteType;  // offset 0xb
    GameCore::Map::Plot::PackedEraType m_eRouteEra;  // offset 0xc
    int16 m_iPlotAppeal;  // offset 0xe
    char m_cUnitCount;  // offset 0x10
    bool m_bImprovementPillaged : 1;  // offset 0x11
    bool m_bRoutePillaged : 1;  // offset 0x11
    bool m_bRouteIsBridgey : 1;  // offset 0x11
    bool m_bStartingPlot : 1;  // offset 0x11
    bool m_bValidFoundLocation : 1;  // offset 0x11
    bool m_bFeatureAdded : 1;  // offset 0x11
    bool m_bIsFeatureVolatile : 1;  // offset 0x11
};
}
#endif // XP2 scaffold
