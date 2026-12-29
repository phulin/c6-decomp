#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot {

using PackedPlayerType = char;

} // namespace GameCore::Map::Plot

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int16.hpp"

namespace GameCore::Map::Plot {

using PackedResourceType = int16;

} // namespace GameCore::Map::Plot

namespace GameCore::Map::Plot {

using PackedFeatureType = int16;

} // namespace GameCore::Map::Plot

namespace GameCore::Map::Plot {

using PackedTerrainType = int16;

} // namespace GameCore::Map::Plot

namespace GameCore::Map::Plot {

using PackedImprovementType = int16;

} // namespace GameCore::Map::Plot

namespace GameCore::Map::Plot {

using PackedDistrictType = int16;

} // namespace GameCore::Map::Plot

namespace GameCore::Map::Plot {

using PackedBuildingType = int16;

} // namespace GameCore::Map::Plot

namespace GameCore::Map::Plot {

using PackedRouteType = char;

} // namespace GameCore::Map::Plot

namespace GameCore::Map::Plot {

using PackedEraType = char;

} // namespace GameCore::Map::Plot

namespace GameCore::Map::Plot {

using ValidDomainsType = int16;

} // namespace GameCore::Map::Plot

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint16.hpp"

namespace GameCore::Map::Plot::Reflection {

struct TerrainVis1 {
    short m_iX;
    short m_iY;
    int16 m_eTerrainType;
    int16 m_eFeatureType;
    uint16 m_uiFeatureLayoutIndex;
    GameCore::ContinentTypes m_eContinentType;
    int16 m_eResourceType;
    uint16 m_iResourceNum;
    char m_iMovementCost;
    char m_iDefenseModifier;
    int16 m_eImprovementType;
    GameCore::Map::Plot::PackedDistrictType m_eDistrictType;
    GameCore::Map::Plot::PackedBuildingType m_eWonderType;
    char m_eRouteType;
    char m_eRiverEFlowDirection;
    char m_eRiverSEFlowDirection;
    char m_eRiverSWFlowDirection;
    char m_iRiverCrossingCount;
    char m_cRiverCrossing;
    bool m_bImprovementPillaged : 1;
    bool m_bRoutePillaged : 1;
    bool m_bHills : 1;
    bool m_bNEOfRiver : 1;
    bool m_bWOfRiver : 1;
    bool m_bNWOfRiver : 1;
    bool m_bNEOfCliff : 1;
    bool m_bWOfCliff : 1;
    bool m_bNWOfCliff : 1;
    bool m_bRoughFeature : 1;
    bool m_bIsAdjacentToLand : 1;
    bool m_bIsImpassable : 1;
    bool m_bFeatureAdded : 1;
    bool m_bIsFeatureVolatile : 1;
};

} // namespace GameCore::Map::Plot::Reflection

namespace GameCore::Map::Plot::Reflection {

struct Constants1 {
    short m_iX;
    short m_iY;
    GameCore::Map::Plot::PackedTerrainType m_eTerrainType;
    GameCore::ContinentTypes m_eContinentType;
    char m_eRiverEFlowDirection;
    char m_eRiverSEFlowDirection;
    char m_eRiverSWFlowDirection;
    char m_iRiverCrossingCount;
    char m_cRiverCrossing;
    char m_cCliffCrossing;
    bool m_bHills : 1;
    bool m_bRoughFeature : 1;
    bool m_bIsAdjacentToLand : 1;
    bool m_bIsImpassable : 1;
    bool m_bNEOfRiver : 1;
    bool m_bWOfRiver : 1;
    bool m_bNWOfRiver : 1;
    bool m_bNEOfCliff : 1;
    bool m_bWOfCliff : 1;
    bool m_bNWOfCliff : 1;
};

} // namespace GameCore::Map::Plot::Reflection

namespace GameCore::Map::Plot::Reflection {

struct Variants1 {
    GameCore::Map::Plot::PackedFeatureType m_eFeatureType;
    uint16 m_uiFeatureLayoutIndex;
    GameCore::Map::Plot::PackedResourceType m_eResourceType;
    uint16 m_iResourceNum;
    GameCore::Map::Plot::PackedImprovementType m_eImprovementType;
    GameCore::Map::Plot::PackedPlayerType m_eImprovementOwner;
    GameCore::Map::Plot::PackedRouteType m_eRouteType;
    GameCore::Map::Plot::PackedEraType m_eRouteEra;
    int16 m_iPlotAppeal;
    char m_cUnitCount;
    bool m_bImprovementPillaged : 1;
    bool m_bRoutePillaged : 1;
    bool m_bRouteIsBridgey : 1;
    bool m_bStartingPlot : 1;
    bool m_bValidFoundLocation : 1;
    bool m_bFeatureAdded : 1;
    bool m_bIsFeatureVolatile : 1;
};

} // namespace GameCore::Map::Plot::Reflection

namespace GameCore::Map::Plot::Reflection {

struct CacheVariants1 {
    bool m_bValidFoundLocation : 1;
    bool m_bChokepoint : 1;
    bool m_bWorkedOverride : 1;
    char m_cWorkerCount;
    char m_iMovementCost;
    char m_iDefenseModifier;
};

} // namespace GameCore::Map::Plot::Reflection

namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class DistrictID; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Map::Plot::Reflection {

struct CityAttributes1 {
    GameCore::Player::ComponentID::IDType m_idWorkingCity;
    GameCore::Player::ComponentID::IDType m_idOwningCity;
    GameCore::Player::ComponentID::IDType m_idDistrict;
    GameCore::Map::Plot::ValidDomainsType m_validDomains;
    uint32 m_uiPlotYieldEffect;
    GameCore::Map::Plot::PackedPlayerType m_ePlayer;
    GameCore::Map::Plot::PackedBuildingType m_eWonderType;
    // XP2 declaration 0x27f8c50
    bool IsValid() const;
    GameCore::PlayerTypes GetPlayer() const;
    GameCore::BuildingTypes GetWonderType() const;
    GameCore::Player::CityID GetWorkingCity() const;
    GameCore::Player::CityID GetOwningCity() const;
    GameCore::Player::DistrictID GetDistrict() const;
};

} // namespace GameCore::Map::Plot::Reflection
