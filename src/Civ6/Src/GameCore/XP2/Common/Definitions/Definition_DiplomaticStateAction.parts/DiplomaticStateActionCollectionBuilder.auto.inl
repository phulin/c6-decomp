#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.h"
namespace GameCore::Definition {
inline const char * DiplomaticStateActionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticStateActions";
}
}
namespace GameCore::Definition {
inline const char * DiplomaticStateActionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AiAllowed, Cost, DiplomaticActionType, StateType, TeamOnly, TransitionToState, Worth "
           "FROM DiplomaticStateActions ORDER BY rowid";
}
}
