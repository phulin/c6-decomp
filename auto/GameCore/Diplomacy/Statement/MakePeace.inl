#pragma once
#include "GameCore/Diplomacy/Statement/MakePeace.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
namespace GameCore::Diplomacy::Statement {
inline MakePeace::MakePeace(Types::Type eType)
    : ProposeAction(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline MakePeace::MakePeace(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetWarState::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), WarTypes::NO_WAR, false);
}
}
