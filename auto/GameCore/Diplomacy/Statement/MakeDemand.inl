#pragma once
#include "GameCore/Diplomacy/Statement/MakeDemand.hpp"
namespace GameCore::Diplomacy::Statement {
inline MakeDemand::MakeDemand(Types::Type eType)
    : MakeDeal(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline MakeDemand* MakeDemand::Create(Types::Type eStatementTypeID, PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<MakeDemand*>(Create(eStatementTypeID));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}
}
