#pragma once
#include "GameCore/Definition/DiplomaticStartStateCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticStartStateCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticStartStates";
}
}
namespace GameCore::Definition {
inline const char * DiplomaticStartStateCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DiplomaticStateType, OpponentCivLevel, PlayerCivLevel FROM DiplomaticStartStates ORDER"
           " BY rowid";
}
}
