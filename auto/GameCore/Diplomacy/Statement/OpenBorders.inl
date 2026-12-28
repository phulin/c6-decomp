#pragma once
#include "GameCore/Diplomacy/Statement/OpenBorders.hpp"
#include "GameCore/Diplomacy/Action/SetOpenBorders.hpp"
namespace GameCore::Diplomacy::Statement {
inline OpenBorders::OpenBorders(Types::Type eType)
    : ProposeAction(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline OpenBorders::OpenBorders(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetOpenBorders::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}
}
