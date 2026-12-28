#pragma once
#include "GameCore/Diplomacy/Statement/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Action/RenewAlliance.hpp"
namespace GameCore::Diplomacy::Statement {
inline RenewAlliance::RenewAlliance(Types::Type eType)
    : ProposeAction(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline RenewAlliance::RenewAlliance(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::RenewAlliance::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}
}
