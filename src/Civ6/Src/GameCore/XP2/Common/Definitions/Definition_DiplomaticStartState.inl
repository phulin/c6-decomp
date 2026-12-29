#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.h"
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
