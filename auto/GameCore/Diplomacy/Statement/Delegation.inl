#pragma once
#include "GameCore/Diplomacy/Statement/Delegation.hpp"
#include "GameCore/Diplomacy/Action/SetDelegation.hpp"
namespace GameCore::Diplomacy::Statement {
inline Delegation::Delegation(Types::Type eType)
    : ProposeAction(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline Delegation::Delegation(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetDelegation::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}
}
