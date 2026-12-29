#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PlotEvalCondition.h"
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
