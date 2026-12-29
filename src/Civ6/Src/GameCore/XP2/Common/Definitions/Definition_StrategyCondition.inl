#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.h"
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
