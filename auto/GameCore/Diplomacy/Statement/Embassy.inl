#pragma once
#include "GameCore/Diplomacy/Statement/Embassy.hpp"
#include "GameCore/Diplomacy/Action/SetEmbassy.hpp"
namespace GameCore::Diplomacy::Statement {
inline Embassy::Embassy(Types::Type eType)
    : ProposeAction(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline Embassy::Embassy(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetEmbassy::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}
}
