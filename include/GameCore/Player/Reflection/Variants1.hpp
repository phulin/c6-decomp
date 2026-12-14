#pragma once

#include "XP2/Types.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Player::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x27d3610 0x27d3650 0x27d3c80 0x27d47c0 0x27e34c0
class Variants1 {
public:
    int m_iScore;  // 0x0
    GameCore::EndTurnBlockingTypes m_eEndTurnBlockingType;  // 0x4
    GameCore::EraTypes m_eEra;  // 0x8
    bool m_bIsAlive;  // 0xc
    bool m_bIsMajor;  // 0xd
    bool m_bIsMinor;  // 0xe
    bool m_bIsFreeCities;  // 0xf
    bool m_bIsTurnActive;  // 0x10
    bool m_bNeedsTurnActiveUpdate;  // 0x11
    bool m_bDynamicTurnsSimultaneousMode;  // 0x12
    bool m_bIsSimultaneousTurns;  // 0x13
    bool m_bIsHuman;  // 0x14
    ::Types::Vector<GameCore::AgendaTypes, ::Types::LinearAlloc::Default<1, 0>> m_aeAgendas;  // 0x18
    ::Types::Vector<GameCore::DiplomaticVisibilityTypes, ::Types::LinearAlloc::Default<1, 0>> m_aeAgendaVisibilities;  // 0x30
};

} // namespace GameCore::Player::Reflection
