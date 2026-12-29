#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.h"
namespace GameCore::GameEras::Reflection {
inline bool PlayerScores1::operator!=(const GameCore::GameEras::Reflection::PlayerScores1 & rhs) const {
    return !(*this == rhs);
}
}
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
namespace GameCore::GameEras::Reflection {
inline bool PlayerScores1::operator==(const GameCore::GameEras::Reflection::PlayerScores1 & rhs) const {
    if (vEraScores.size() != rhs.vEraScores.size()) return false;
    for (uint i = 0; i < vEraScores.size(); ++i)
        if (vEraScores[i] != rhs.vEraScores[i]) return false;
    return iEraScorePerTechBoost == rhs.iEraScorePerTechBoost &&
           iEraScorePerCivicBoost == rhs.iEraScorePerCivicBoost &&
           iEraScorePerCityReligionConversion == rhs.iEraScorePerCityReligionConversion &&
           iEraScorePerDistrictConstructed == rhs.iEraScorePerDistrictConstructed &&
           iEraScorePerCorpsKilled == rhs.iEraScorePerCorpsKilled &&
           iEraScorePerArmyKilled == rhs.iEraScorePerArmyKilled &&
           iEraScorePerTradeRouteCompleted == rhs.iEraScorePerTradeRouteCompleted &&
           iEraScorePerContinentDiscovered == rhs.iEraScorePerContinentDiscovered &&
           iEraScorePerNaturalWonderDiscovered == rhs.iEraScorePerNaturalWonderDiscovered &&
           iEraScorePerNonBarbarianUnitSeaKilled == rhs.iEraScorePerNonBarbarianUnitSeaKilled &&
           iEraScorePerScienceBuildingConstructed == rhs.iEraScorePerScienceBuildingConstructed &&
           iEraScorePerCultureBuildingConstructed == rhs.iEraScorePerCultureBuildingConstructed &&
           iEraScorePerAerodromeBuildingConstructed == rhs.iEraScorePerAerodromeBuildingConstructed &&
           iEraScorePerIndustrialBuildingConstructed == rhs.iEraScorePerIndustrialBuildingConstructed &&
           iEraScorePerSpySuccessfulMission == rhs.iEraScorePerSpySuccessfulMission &&
           iEraScorePerArtifactExtracted == rhs.iEraScorePerArtifactExtracted &&
           iEraScorePerGreatPersonEarned == rhs.iEraScorePerGreatPersonEarned &&
           iEraScorePerNonBarbarianUnitKilledByGDR == rhs.iEraScorePerNonBarbarianUnitKilledByGDR &&
           iEraScorePerCurrentTech == rhs.iEraScorePerCurrentTech &&
           iEraScorePerCurrentCivic == rhs.iEraScorePerCurrentCivic &&
           iEraScorePerUnitPromotionEarned == rhs.iEraScorePerUnitPromotionEarned;
}
}
