#pragma once
#include "GameCore/Definition/DiplomaticStateActionCollectionBuilder.hpp"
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
