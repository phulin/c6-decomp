#pragma once

#include "Reconstruction/inc/Libraries.hpp"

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

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::GameEras::Reflection {

struct PlayerChoices1 {
    eastl::vector<GameCore::CommemorationTypes, eastl::allocator> vCommemorateOptions;
    eastl::vector<int, eastl::allocator> vComplimentOptions;
    eastl::vector<GameCore::CommemorationTypes, eastl::allocator> vActiveCommemorations;
    int iNumAllowedCommemorations;
    // XP2 declaration 0x274c7a0
    bool operator==(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const;
    // XP2 declaration 0x274c610
    bool operator!=(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const;
};

struct PlayerThresholds1 {
    int iGoldenAgeThreshold;
    int iDarkAgeThreshold;
    int iGoldenAgeBaseThreshold;
    int iDarkAgeBaseThreshold;
    int iBaseline;
    eastl::vector<int, eastl::allocator> vThresholdShifts;
    // XP2 declaration 0x274c940
    bool operator==(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const;
    // XP2 declaration 0x274c620
    bool operator!=(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const;
};

} // namespace GameCore::GameEras::Reflection

#include "CivTech/Libs/Types/Types_Array.h"

namespace GameCore::GameEras::Reflection {

struct Variants1 {
    GameCore::EraTypes m_eCurrentEra;
    GameCore::EraTypes m_eFinalEra;
    int m_iCurrentEraStartTurn;
    int m_iCurrentEraMinimumEndTurn;
    int m_iCurrentEraMaximumEndTurn;
    int m_iCurrentEraNumPlayersMoreAdvanced;
    int m_iCurrentEraNumPlayersAsOrLessAdvanced;
    int m_iNextEraCountdown;
    ::Types::StaticArray<bool, 64> m_abCurrentGoldenAges;
    ::Types::StaticArray<bool, 64> m_abCurrentHeroicGoldenAges;
    ::Types::StaticArray<bool, 64> m_abCurrentDarkAges;
    ::Types::StaticArray<bool, 64> m_abAlwaysAllowCommemorationQuest;
    ::Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64> m_akCurrentPlayerScores;
    ::Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64> m_akPreviousPlayerScores;
    ::Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64> m_akPreviousPreviousPlayerScores;
    ::Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64> m_akCurrentPlayerChoices;
    ::Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64> m_akCurrentPlayerThresholds;
    ::Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64> m_akPreviousPlayerThresholds;
    // XP2 declaration 0x274bc90
    bool operator==(const GameCore::GameEras::Reflection::Variants1 & rhs) const;
};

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

namespace GameCore::GameEras::Reflection {
inline bool PlayerChoices1::operator!=(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const {
    return !(*this == rhs);
}
}
namespace GameCore::GameEras::Reflection {
inline bool PlayerChoices1::operator==(const PlayerChoices1& rhs) const {
    return vCommemorateOptions == rhs.vCommemorateOptions &&
           vComplimentOptions == rhs.vComplimentOptions &&
           vActiveCommemorations == rhs.vActiveCommemorations &&
           iNumAllowedCommemorations == rhs.iNumAllowedCommemorations;
}
}

namespace GameCore::GameEras::Reflection {
inline bool PlayerThresholds1::operator!=(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const {
    return !(*this == rhs);
}
}
namespace GameCore::GameEras::Reflection {
inline bool PlayerThresholds1::operator==(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const {
    if (vThresholdShifts.size() != rhs.vThresholdShifts.size()) return false;
    for (uint i = 0; i < vThresholdShifts.size(); ++i)
        if (vThresholdShifts[i] != rhs.vThresholdShifts[i]) return false;
    return iGoldenAgeThreshold == rhs.iGoldenAgeThreshold &&
           iDarkAgeThreshold == rhs.iDarkAgeThreshold &&
           iGoldenAgeBaseThreshold == rhs.iGoldenAgeBaseThreshold &&
           iDarkAgeBaseThreshold == rhs.iDarkAgeBaseThreshold &&
           iBaseline == rhs.iBaseline;
}
}

namespace GameCore::GameEras::Reflection {
inline bool Variants1::operator==(const Variants1& rhs) const {
    if (m_eCurrentEra != rhs.m_eCurrentEra) return false;
    if (m_eFinalEra != rhs.m_eFinalEra) return false;
    if (m_iCurrentEraStartTurn != rhs.m_iCurrentEraStartTurn) return false;
    if (m_iCurrentEraMinimumEndTurn != rhs.m_iCurrentEraMinimumEndTurn) return false;
    if (m_iCurrentEraMaximumEndTurn != rhs.m_iCurrentEraMaximumEndTurn) return false;
    if (m_iCurrentEraNumPlayersMoreAdvanced != rhs.m_iCurrentEraNumPlayersMoreAdvanced) return false;
    if (m_iCurrentEraNumPlayersAsOrLessAdvanced != rhs.m_iCurrentEraNumPlayersAsOrLessAdvanced) return false;
    if (m_iNextEraCountdown != rhs.m_iNextEraCountdown) return false;
    if (m_abCurrentGoldenAges.size() != rhs.m_abCurrentGoldenAges.size()) return false;
    if (m_abCurrentHeroicGoldenAges.size() != rhs.m_abCurrentHeroicGoldenAges.size()) return false;
    if (m_abCurrentDarkAges.size() != rhs.m_abCurrentDarkAges.size()) return false;
    if (m_abAlwaysAllowCommemorationQuest.size() != rhs.m_abAlwaysAllowCommemorationQuest.size()) return false;
    if (m_akCurrentPlayerScores.size() != rhs.m_akCurrentPlayerScores.size()) return false;
    if (m_akPreviousPlayerScores.size() != rhs.m_akPreviousPlayerScores.size()) return false;
    if (m_akPreviousPreviousPlayerScores.size() != rhs.m_akPreviousPreviousPlayerScores.size()) return false;
    if (m_akCurrentPlayerChoices.size() != rhs.m_akCurrentPlayerChoices.size()) return false;
    if (m_akCurrentPlayerThresholds.size() != rhs.m_akCurrentPlayerThresholds.size()) return false;
    if (m_akPreviousPlayerThresholds.size() != rhs.m_akPreviousPlayerThresholds.size()) return false;
    for (uint i = 0; i < m_abCurrentGoldenAges.size(); ++i)
        if (m_abCurrentGoldenAges[i] != rhs.m_abCurrentGoldenAges[i]) return false;
    for (uint i = 0; i < m_abCurrentHeroicGoldenAges.size(); ++i)
        if (m_abCurrentHeroicGoldenAges[i] != rhs.m_abCurrentHeroicGoldenAges[i]) return false;
    for (uint i = 0; i < m_abCurrentDarkAges.size(); ++i)
        if (m_abCurrentDarkAges[i] != rhs.m_abCurrentDarkAges[i]) return false;
    for (uint i = 0; i < m_abAlwaysAllowCommemorationQuest.size(); ++i)
        if (m_abAlwaysAllowCommemorationQuest[i] != rhs.m_abAlwaysAllowCommemorationQuest[i]) return false;
    for (uint i = 0; i < m_akCurrentPlayerScores.size(); ++i)
        if (m_akCurrentPlayerScores[i] != rhs.m_akCurrentPlayerScores[i]) return false;
    for (uint i = 0; i < m_akPreviousPlayerScores.size(); ++i)
        if (m_akPreviousPlayerScores[i] != rhs.m_akPreviousPlayerScores[i]) return false;
    for (uint i = 0; i < m_akPreviousPreviousPlayerScores.size(); ++i)
        if (m_akPreviousPreviousPlayerScores[i] != rhs.m_akPreviousPreviousPlayerScores[i]) return false;
    for (uint i = 0; i < m_akCurrentPlayerChoices.size(); ++i)
        if (m_akCurrentPlayerChoices[i] != rhs.m_akCurrentPlayerChoices[i]) return false;
    for (uint i = 0; i < m_akCurrentPlayerThresholds.size(); ++i)
        if (m_akCurrentPlayerThresholds[i] != rhs.m_akCurrentPlayerThresholds[i]) return false;
    for (uint i = 0; i < m_akPreviousPlayerThresholds.size(); ++i)
        if (m_akPreviousPlayerThresholds[i] != rhs.m_akPreviousPlayerThresholds[i]) return false;
    return true;
}
}
