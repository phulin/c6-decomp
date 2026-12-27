#pragma once
#include "GameCore/Definition/StrategyConditionCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * StrategyConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StrategyConditions";
}
}
namespace GameCore::Definition {
inline const char * StrategyConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ConditionFunction, Disqualifier, Exclusive, Forbidden, StrategyType, StringValue, "
           "ThresholdValue FROM StrategyConditions ORDER BY rowid";
}
}
