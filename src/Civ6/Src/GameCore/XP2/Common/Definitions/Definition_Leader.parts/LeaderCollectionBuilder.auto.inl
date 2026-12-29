#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
namespace GameCore::Definition {
inline const char * LeaderCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Leaders";
}
}
namespace GameCore::Definition {
inline const char * LeaderCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, InheritFrom, IsBarbarianLeader, LeaderType, Name, OperationList, SameSexPercentage, "
           "SceneLayers, Sex FROM Leaders ORDER BY rowid";
}
}
