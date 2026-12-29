#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Defeat.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Diplomacy::Statement {
inline Action::Types::Type Defeat::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }
}
namespace GameCore::Diplomacy::Statement {
inline Defeat::Defeat(Types::Type eType)
    : Instance(eType) {}
}
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Diplomacy::Statement {
inline Defeat* Defeat::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, const AI::AiStateInformation* pkAiState) {
    auto* statement = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Statement_Defeat.cpp"),
        83, 51, 0) Defeat(Types::Type::DEFEAT);
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    if (pkAiState) statement->SetAiInformation(*pkAiState);
    statement->SetInitiator(eFromPlayer);
    return statement;
}
}
