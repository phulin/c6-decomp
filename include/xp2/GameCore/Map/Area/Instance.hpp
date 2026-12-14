#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Area {

class Instance {
public:
    // XP2 declaration 0x2d01420
    ~Instance();
private:
    int m_iID;  // 0x0
    int m_iPlotCount;  // 0x4
    int m_iCoastalPlotCount;  // 0x8
    int m_iCoastalHillMtnCount;  // 0xc
    int m_iOwnedPlotCount;  // 0x10
    int m_iRiverEdgeCount;  // 0x14
    int m_iUnitCount;  // 0x18
    int m_iCityCount;  // 0x1c
    int m_iTotalPopulation;  // 0x20
    int m_iStartingPlotCount;  // 0x24
    int m_iNaturalWonderCount;  // 0x28
    xp2::Type<"int[64]"> m_aiUnitsPerPlayer;  // 0x2c
    xp2::Type<"int[64]"> m_aiCitiesPerPlayer;  // 0x12c
    xp2::Type<"int[64]"> m_aiPopulationPerPlayer;  // 0x22c
    xp2::Type<"int[64]"> m_aiFreeSpecialist;  // 0x32c
    xp2::Type<"int[64]"> m_aiRevealedPlotCount;  // 0x42c
    xp2::Type<"GameCore::YieldIndexList<int>[64]"> m_aaiYieldRateModifier;  // 0x530
    xp2::Type<"GameCore::Containers::IntVector"> m_aiResourceCount;  // 0xd30
    xp2::Type<"GameCore::Containers::IntVector"> m_aiImprovementCount;  // 0xd50
    GameCore::Map::Area::Boundaries m_Boundaries;  // 0xd70
    bool m_bWater;  // 0xd80
    bool m_bMountains;  // 0xd81
    bool m_bCanyons;  // 0xd82
};

} // namespace xp2::GameCore::Map::Area
