#pragma once
#include "GameCore/Definition/DiplomaticStateCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticStateCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticStates";
}
}
namespace GameCore::Definition {
inline const char * DiplomaticStateCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DiplomaticYieldBonus, Name, RelationshipLevel, StateType FROM DiplomaticStates ORDER "
           "BY rowid";
}
}
