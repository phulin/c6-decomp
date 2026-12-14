#pragma once

#include "xp2/types.hpp"

#include <EASTL/vector.h>

namespace GameCore::GameEras::Reflection {

// Linux XP2 RVA 0x274c3f0 (implicit default constructor)
// Linux XP2 RVA 0x274c420 (implicit copy assignment)
// Linux XP2 RVA 0x274c470 (implicit destructor)
class PlayerScores1 {
public:
    bool operator!=(const PlayerScores1& rhs) const;
    bool operator==(const PlayerScores1& rhs) const;
    eastl::vector<int> vEraScores;  // 0x0
    int iEraScorePerTechBoost;  // 0x20
    int iEraScorePerCivicBoost;  // 0x24
    int iEraScorePerCurrentTech;  // 0x28
    int iEraScorePerCurrentCivic;  // 0x2c
    int iEraScorePerCityReligionConversion;  // 0x30
    int iEraScorePerDistrictConstructed;  // 0x34
    int iEraScorePerCorpsKilled;  // 0x38
    int iEraScorePerArmyKilled;  // 0x3c
    int iEraScorePerTradeRouteCompleted;  // 0x40
    int iEraScorePerContinentDiscovered;  // 0x44
    int iEraScorePerNaturalWonderDiscovered;  // 0x48
    int iEraScorePerNonBarbarianUnitSeaKilled;  // 0x4c
    int iEraScorePerScienceBuildingConstructed;  // 0x50
    int iEraScorePerCultureBuildingConstructed;  // 0x54
    int iEraScorePerAerodromeBuildingConstructed;  // 0x58
    int iEraScorePerIndustrialBuildingConstructed;  // 0x5c
    int iEraScorePerSpySuccessfulMission;  // 0x60
    int iEraScorePerArtifactExtracted;  // 0x64
    int iEraScorePerGreatPersonEarned;  // 0x68
    int iEraScorePerNonBarbarianUnitKilledByGDR;  // 0x6c
    int iEraScorePerUnitPromotionEarned;  // 0x70
};

} // namespace GameCore::GameEras::Reflection
