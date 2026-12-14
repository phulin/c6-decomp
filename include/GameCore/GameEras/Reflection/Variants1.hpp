#pragma once

#include "xp2/types.hpp"
#include "GameCore/GameEras/Reflection/PlayerChoices1.hpp"
#include "GameCore/GameEras/Reflection/PlayerScores1.hpp"
#include "GameCore/GameEras/Reflection/PlayerThresholds1.hpp"
#include <array>

namespace GameCore::GameEras::Reflection {

// Linux XP2 RVA 0x274c9f0 (implicit default constructor)
// Linux XP2 RVA 0x274cc90 (implicit destructor)
// Linux XP2 RVA 0x274cce0 (implicit copy assignment)
class Variants1 {
public:
    bool operator==(const Variants1& rhs) const;
    GameCore::EraTypes m_eCurrentEra;  // 0x0
    GameCore::EraTypes m_eFinalEra;  // 0x4
    int m_iCurrentEraStartTurn;  // 0x8
    int m_iCurrentEraMinimumEndTurn;  // 0xc
    int m_iCurrentEraMaximumEndTurn;  // 0x10
    int m_iCurrentEraNumPlayersMoreAdvanced;  // 0x14
    int m_iCurrentEraNumPlayersAsOrLessAdvanced;  // 0x18
    int m_iNextEraCountdown;  // 0x1c
    std::array<bool, 64> m_abCurrentGoldenAges;  // 0x20
    std::array<bool, 64> m_abCurrentHeroicGoldenAges;  // 0x60
    std::array<bool, 64> m_abCurrentDarkAges;  // 0xa0
    std::array<bool, 64> m_abAlwaysAllowCommemorationQuest;  // 0xe0
    std::array<PlayerScores1, 64> m_akCurrentPlayerScores;  // 0x120
    std::array<PlayerScores1, 64> m_akPreviousPlayerScores;  // 0x1f20
    std::array<PlayerScores1, 64> m_akPreviousPreviousPlayerScores;  // 0x3d20
    std::array<PlayerChoices1, 64> m_akCurrentPlayerChoices;  // 0x5b20
    std::array<PlayerThresholds1, 64> m_akCurrentPlayerThresholds;  // 0x7520
    std::array<PlayerThresholds1, 64> m_akPreviousPlayerThresholds;  // 0x8320
};

} // namespace GameCore::GameEras::Reflection
