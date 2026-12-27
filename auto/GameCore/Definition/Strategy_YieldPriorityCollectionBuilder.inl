#pragma once
#include "GameCore/Definition/Strategy_YieldPriorityCollectionBuilder.hpp"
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
