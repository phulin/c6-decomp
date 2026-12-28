#pragma once
#include "GameCore/Diplomacy/Statement/DeclareFriend.hpp"
#include "GameCore/Diplomacy/Action/SetFriend.hpp"
namespace GameCore::Diplomacy::Statement {
inline DeclareFriend::DeclareFriend(Types::Type eType)
    : ProposeAction(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline DeclareFriend::DeclareFriend(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetFriend::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true, false);
}
}
