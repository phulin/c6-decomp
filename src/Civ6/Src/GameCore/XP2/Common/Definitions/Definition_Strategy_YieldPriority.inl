#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.h"
namespace GameCore::Definition {
inline const char * Strategy_YieldPriorityCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Strategy_YieldPriorities";
}
}
namespace GameCore::Definition {
inline const char * Strategy_YieldPriorityCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PercentageDelta, PseudoYieldType, StrategyType, YieldType FROM "
           "Strategy_YieldPriorities ORDER BY rowid";
}
}
