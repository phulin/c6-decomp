#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_Priority.h"
namespace GameCore::Definition {
inline const char * Strategy_PriorityCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Strategy_Priorities";
}
}
namespace GameCore::Definition {
inline const char * Strategy_PriorityCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ListType, StrategyType FROM Strategy_Priorities ORDER BY rowid";
}
}
