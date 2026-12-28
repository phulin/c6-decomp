#pragma once
#include "GameCore/Diplomacy/Statement/Greeting.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
namespace GameCore::Diplomacy::Statement {
inline Action::Types::Type Greeting::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }
}
namespace GameCore::Diplomacy::Statement {
inline Greeting::Greeting(Types::Type eType)
    : Instance(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline Greeting* Greeting::Create(Types::Type eStatementTypeID, PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<Greeting*>(Create(eStatementTypeID));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}
}
namespace GameCore::Diplomacy::Statement {
inline Greeting* Greeting::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<Greeting*>(Create(Types::Type::GREETING));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}
}
