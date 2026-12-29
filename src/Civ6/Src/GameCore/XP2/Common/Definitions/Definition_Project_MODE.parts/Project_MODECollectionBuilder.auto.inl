#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_MODE.h"
namespace GameCore::Definition {
inline const char * Project_MODECollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Projects_MODE";
}
}
namespace GameCore::Definition {
inline const char * Project_MODECollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PrereqImprovement, ProjectType, ResourceType FROM Projects_MODE ORDER BY rowid";
}
}
