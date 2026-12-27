#pragma once
#include "GameCore/Definition/PlotEvalConditionCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * PlotEvalConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from PlotEvalConditions";
}
}
namespace GameCore::Definition {
inline const char * PlotEvalConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ConditionType, GoodTooltipString, GoodValue, PoorTooltipString, PoorValue, Value FROM "
           "PlotEvalConditions ORDER BY rowid";
}
}
