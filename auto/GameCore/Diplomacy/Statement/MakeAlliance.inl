#pragma once
#include "GameCore/Diplomacy/Statement/MakeAlliance.hpp"
#include "GameCore/Diplomacy/Action/SetAllied.hpp"
namespace GameCore::Diplomacy::Statement {
inline MakeAlliance::MakeAlliance(Types::Type eType)
    : ProposeAction(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline MakeAlliance::MakeAlliance(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetAllied::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}
}
