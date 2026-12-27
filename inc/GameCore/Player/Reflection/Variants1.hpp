#pragma once

#include "Libraries.hpp"

#include "GameCore/AgendaTypes.hpp"
#include "GameCore/DiplomaticVisibilityTypes.hpp"
#include "GameCore/EndTurnBlockingTypes.hpp"
#include "GameCore/EraTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Player::Reflection {

struct Variants1 {
    int m_iScore;
    GameCore::EndTurnBlockingTypes m_eEndTurnBlockingType;
    GameCore::EraTypes m_eEra;
    bool m_bIsAlive;
    bool m_bIsMajor;
    bool m_bIsMinor;
    bool m_bIsFreeCities;
    bool m_bIsTurnActive;
    bool m_bNeedsTurnActiveUpdate;
    bool m_bDynamicTurnsSimultaneousMode;
    bool m_bIsSimultaneousTurns;
    bool m_bIsHuman;
    ::Types::Vector<GameCore::AgendaTypes, ::Types::LinearAlloc::Default<1, 0> > m_aeAgendas;
    ::Types::Vector<GameCore::DiplomaticVisibilityTypes, ::Types::LinearAlloc::Default<1, 0> > m_aeAgendaVisibilities;
    bool operator==(const GameCore::Player::Reflection::Variants1 &) const;
};

} // namespace GameCore::Player::Reflection
