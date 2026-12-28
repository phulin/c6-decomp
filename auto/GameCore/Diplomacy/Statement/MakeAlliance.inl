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
#include "GameCore/Diplomacy/Manager.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Diplomacy::Statement {
inline MakeAlliance* MakeAlliance::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeAlliance.cpp",
        64, 51, 0) MakeAlliance(Types::Type::MAKE_ALLIANCE, eFromPlayer, eToPlayer);
}
}
