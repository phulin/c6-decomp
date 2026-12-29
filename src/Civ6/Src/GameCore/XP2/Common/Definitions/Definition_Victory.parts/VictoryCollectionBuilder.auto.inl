#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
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
