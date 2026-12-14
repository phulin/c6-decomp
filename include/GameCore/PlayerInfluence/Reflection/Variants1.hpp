#pragma once

#include "xp2/types.hpp"
#include <array>

namespace GameCore::PlayerInfluence::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x27de950
    Variants1();
    // XP2 declaration 0x27de970
    GameCore::PlayerInfluence::Reflection::Variants1 & operator=(const GameCore::PlayerInfluence::Reflection::Variants1 &);
    // XP2 declaration 0x27e0f60
    Variants1(GameCore::PlayerInfluence::Reflection::Variants1 &&);
    // XP2 declaration 0x27e1590
    Variants1(const GameCore::PlayerInfluence::Reflection::Variants1 &);
private:
    bool m_bCanGiveInfluence;  // 0x0
    bool m_bCanReceiveInfluence;  // 0x1
    GameCore::FixedPoint m_xPointsEarned;  // 0x4
    GameCore::FixedPoint m_xPointsPerTurn;  // 0x8
    int m_iPointsThreshold;  // 0xc
    int m_iTokensPerThreshold;  // 0x10
    int m_iTokensToGive;  // 0x14
    GameCore::PlayerTypes m_eSuzerainPlayer;  // 0x18
    bool m_bIsSuzerainUniqueBonusDisabled;  // 0x1c
    int m_iMostTokensReceived;  // 0x20
    int m_iLevyTurnCounter;  // 0x24
    int m_iLevyTurnLimit;  // 0x28
    std::array<int, 64> m_aiTokensReceived;  // 0x2c
    std::array<bool, 64> m_abCanGiveInfluenceToPlayer;  // 0x12c
};

} // namespace GameCore::PlayerInfluence::Reflection
