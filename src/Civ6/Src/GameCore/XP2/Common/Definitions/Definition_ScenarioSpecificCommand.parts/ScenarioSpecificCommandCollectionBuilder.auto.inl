#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScenarioSpecificCommand.h"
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
