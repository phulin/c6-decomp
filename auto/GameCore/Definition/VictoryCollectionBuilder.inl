#pragma once
#include "GameCore/Definition/VictoryCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * VictoryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Victories";
}
}
namespace GameCore::Definition {
inline const char * VictoryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Blurb, CriticalPercentage, Description, EnabledByDefault, Icon, Name, OneMoreTurn, "
           "RequirementSetId, RequiresMultipleTeams, VictoryType FROM Victories ORDER BY rowid";
}
}
