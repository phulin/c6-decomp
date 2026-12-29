#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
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
