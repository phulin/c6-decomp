#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map::Reflection {

struct Constants1 {
    int m_iGridWidth;
    int m_iGridHeight;
    int m_iGridSize;
    int m_iTopLatitude;
    int m_iBottomLatitude;
    GameCore::MapSizeTypes m_eMapSizeType;
    bool m_bWrapX;
    bool m_bWrapY;
};

} // namespace GameCore::Map::Reflection

namespace GameCore::Map::Reflection {

struct Counts1 {
    int m_iLandPlots;
    int m_iOwnedPlots;
    int m_iNaturalWonderCount;
};

} // namespace GameCore::Map::Reflection

#include "Civ6/Src/GameCore/Interfaces/GameCore_Containers.h"

namespace GameCore::Map::Reflection {

struct Resources1 {
    GameCore::Containers::IntVector m_aiResourceCount;
    GameCore::Containers::IntVector m_aiLandResourceCount;
};

} // namespace GameCore::Map::Reflection

namespace GameCore::Map::Reflection {

struct RiverInfo1 {
    char m_eRiverEFlowDirection;
    char m_eRiverSEFlowDirection;
    char m_eRiverSWFlowDirection;
    char m_eRiverWFlowDirection;
    char m_eRiverNWFlowDirection;
    char m_eRiverNEFlowDirection;
    char m_iRiverCrossingCount;
    char m_cRiverCrossing;
    bool m_bWOfRiver;
    bool m_bNWOfRiver;
    bool m_bNEOfRiver;
    bool m_bEOfRiver;
    bool m_bSEOfRiver;
    bool m_bSWOfRiver;
};

} // namespace GameCore::Map::Reflection

namespace GameCore::Map::Reflection {

struct CoastalLowLand1 {
    GameCore::CoastalLowlandTypes m_eLowland;
    int m_iPlotIndex;
    GameCore::TerrainTypes m_eStartingTerrain;
    GameCore::Map::Reflection::RiverInfo1 m_kStartingRiverInfo;
    bool m_bFlooded;
    bool m_bSubmerged;
    bool m_bProtected;
};

} // namespace GameCore::Map::Reflection

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Map::Reflection {

struct CoastalLowLandProtection1 {
    GameCore::Player::CityID m_kCity;
    GameCore::DefinitionTypes::TypeHash m_eObjectKind;
    GameCore::HashID m_eObjectType;
    int m_iPercentComplete;
    GameCore::PlotCoord m_kLocation;
};

} // namespace GameCore::Map::Reflection

namespace GameCore::Map::Reflection {

struct RiverFlood1 {
    int m_iTurn;
    int m_iDuration;
    GameCore::RandomEventSeverityTypes m_eSeverity;
    bool m_bMitigated;
};

} // namespace GameCore::Map::Reflection
