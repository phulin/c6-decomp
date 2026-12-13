#pragma once

#if 0 // XP2 scaffold
// GameCore::PlayerInfluence::Reflection::Variants1
namespace GameCore::PlayerInfluence::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x27de950
    Variants1();
    // XP2 declaration 0x27de970
    GameCore::PlayerInfluence::Reflection::Variants1 & operator=(const GameCore::PlayerInfluence::Reflection::Variants1 &);
    // XP2 declaration 0x27e0f60
    Variants1(GameCore::PlayerInfluence::Reflection::Variants1 &&);
    // XP2 declaration 0x27e1590
    Variants1(const GameCore::PlayerInfluence::Reflection::Variants1 &);
    bool m_bCanGiveInfluence;  // offset 0x0
    bool m_bCanReceiveInfluence;  // offset 0x1
    GameCore::FixedPoint m_xPointsEarned;  // offset 0x4
    GameCore::FixedPoint m_xPointsPerTurn;  // offset 0x8
    int m_iPointsThreshold;  // offset 0xc
    int m_iTokensPerThreshold;  // offset 0x10
    int m_iTokensToGive;  // offset 0x14
    GameCore::PlayerTypes m_eSuzerainPlayer;  // offset 0x18
    bool m_bIsSuzerainUniqueBonusDisabled;  // offset 0x1c
    int m_iMostTokensReceived;  // offset 0x20
    int m_iLevyTurnCounter;  // offset 0x24
    int m_iLevyTurnLimit;  // offset 0x28
    Types::StaticArray<int, 64> m_aiTokensReceived;  // offset 0x2c
    Types::StaticArray<bool, 64> m_abCanGiveInfluenceToPlayer;  // offset 0x12c
    // No separate body
    bool operator==(const GameCore::PlayerInfluence::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold
