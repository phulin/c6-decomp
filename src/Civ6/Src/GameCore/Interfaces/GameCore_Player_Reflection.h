#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player::Reflection {

struct Constants1 {
    GameCore::PlayerTypes m_id;
    GameCore::TeamTypes m_team;
    GameCore::CivilizationTypes m_eCivilization;
    bool m_bWasEverAlive;
    // XP2 declaration 0x27e33d0
    Constants1();
};

} // namespace GameCore::Player::Reflection

#include "CivTech/Libs/Types/Types_Vector.h"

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

inline Constants1::Constants1()
    : m_id(static_cast<decltype(m_id)>(-1)), m_team(static_cast<decltype(m_team)>(-1)), m_eCivilization(static_cast<decltype(m_eCivilization)>(-1)) {}
}
