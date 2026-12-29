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

} // namespace GameCore::GameEras::Reflection

namespace GameCore::GameEras::Reflection {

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

} // namespace GameCore::GameEras::Reflection
