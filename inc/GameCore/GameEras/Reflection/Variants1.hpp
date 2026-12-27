#pragma once

#include "Libraries.hpp"

#include "GameCore/EraTypes.hpp"
#include "GameCore/GameEras/Reflection/PlayerChoices1.hpp"
#include "GameCore/GameEras/Reflection/PlayerScores1.hpp"
#include "GameCore/GameEras/Reflection/PlayerThresholds1.hpp"
#include "Types/StaticArray.hpp"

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
