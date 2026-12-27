#pragma once
#include "GameCore/Definition/StrategyCollectionBuilder.hpp"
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
