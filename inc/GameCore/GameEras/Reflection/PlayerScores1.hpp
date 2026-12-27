#pragma once

#include "Libraries.hpp"

namespace GameCore::GameEras::Reflection {

struct PlayerScores1 {
    eastl::vector<int, eastl::allocator> vEraScores;
    int iEraScorePerTechBoost;
    int iEraScorePerCivicBoost;
    int iEraScorePerCurrentTech;
    int iEraScorePerCurrentCivic;
    int iEraScorePerCityReligionConversion;
    int iEraScorePerDistrictConstructed;
    int iEraScorePerCorpsKilled;
    int iEraScorePerArmyKilled;
    int iEraScorePerTradeRouteCompleted;
    int iEraScorePerContinentDiscovered;
    int iEraScorePerNaturalWonderDiscovered;
    int iEraScorePerNonBarbarianUnitSeaKilled;
    int iEraScorePerScienceBuildingConstructed;
    int iEraScorePerCultureBuildingConstructed;
    int iEraScorePerAerodromeBuildingConstructed;
    int iEraScorePerIndustrialBuildingConstructed;
    int iEraScorePerSpySuccessfulMission;
    int iEraScorePerArtifactExtracted;
    int iEraScorePerGreatPersonEarned;
    int iEraScorePerNonBarbarianUnitKilledByGDR;
    int iEraScorePerUnitPromotionEarned;
    // XP2 declaration 0x274c630
    bool operator==(const GameCore::GameEras::Reflection::PlayerScores1 & rhs) const;
    // XP2 declaration 0x274c600
    bool operator!=(const GameCore::GameEras::Reflection::PlayerScores1 & rhs) const;
};

} // namespace GameCore::GameEras::Reflection
