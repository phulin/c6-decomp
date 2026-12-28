#pragma once
#include "GameCore/Diplomacy/Statement/Defeat.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Diplomacy::Statement {
inline Action::Types::Type Defeat::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }
}
namespace GameCore::Diplomacy::Statement {
inline Defeat::Defeat(Types::Type eType)
    : Instance(eType) {}
}
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Diplomacy::Statement {
inline Defeat* Defeat::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, const AI::AiStateInformation* pkAiState) {
    auto* statement = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Defeat.cpp",
        83, 51, 0) Defeat(Types::Type::DEFEAT);
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    if (pkAiState) statement->SetAiInformation(*pkAiState);
    statement->SetInitiator(eFromPlayer);
    return statement;
}
}
