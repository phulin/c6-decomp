#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
namespace GameCore::Definition {
inline const char * StrategyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Strategies";
}
}
namespace GameCore::Definition {
inline const char * StrategyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, NumConditionsNeeded, StrategyType, VictoryType FROM Strategies ORDER BY rowid";
}
}
