#pragma once
#include "GameCore/Definition/ScenarioSpecificCommandCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * ScenarioSpecificCommandCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ScenarioSpecificCommand";
}
}
namespace GameCore::Definition {
inline const char * ScenarioSpecificCommandCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CommandName, TargetHeuristic, TraitName FROM ScenarioSpecificCommand ORDER BY rowid";
}
}
