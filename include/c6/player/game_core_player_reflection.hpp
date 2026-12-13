#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::Reflection::Constants1
namespace GameCore::Player::Reflection {
struct Constants1 {
public:
    // XP2 declaration 0x27e33d0
    Constants1();
    GameCore::PlayerTypes m_id;  // offset 0x0
    GameCore::TeamTypes m_team;  // offset 0x4
    GameCore::CivilizationTypes m_eCivilization;  // offset 0x8
    bool m_bWasEverAlive;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Reflection::Variants1
namespace GameCore::Player::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x27d3610
    Variants1();
    // XP2 declaration 0x27d3650
    ~Variants1();
    // XP2 declaration 0x27d3c80
    Variants1(GameCore::Player::Reflection::Variants1 &&);
    // XP2 declaration 0x27d47c0
    Variants1(const GameCore::Player::Reflection::Variants1 &);
    // XP2 declaration 0x27e34c0
    GameCore::Player::Reflection::Variants1 & operator=(const GameCore::Player::Reflection::Variants1 &);
    int m_iScore;  // offset 0x0
    GameCore::EndTurnBlockingTypes m_eEndTurnBlockingType;  // offset 0x4
    GameCore::EraTypes m_eEra;  // offset 0x8
    bool m_bIsAlive;  // offset 0xc
    bool m_bIsMajor;  // offset 0xd
    bool m_bIsMinor;  // offset 0xe
    bool m_bIsFreeCities;  // offset 0xf
    bool m_bIsTurnActive;  // offset 0x10
    bool m_bNeedsTurnActiveUpdate;  // offset 0x11
    bool m_bDynamicTurnsSimultaneousMode;  // offset 0x12
    bool m_bIsSimultaneousTurns;  // offset 0x13
    bool m_bIsHuman;  // offset 0x14
    Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1, 0> > m_aeAgendas;  // offset 0x18
    Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1, 0> > m_aeAgendaVisibilities;  // offset 0x30
    // No separate body
    bool operator==(const GameCore::Player::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold
