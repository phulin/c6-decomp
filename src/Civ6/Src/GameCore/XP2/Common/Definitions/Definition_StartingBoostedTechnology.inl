#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.h"
namespace GameCore::Definition {
inline const char * StartingBoostedTechnologyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingBoostedTechnologies";
}
}
namespace GameCore::Definition {
inline const char * StartingBoostedTechnologyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Era, Technology FROM StartingBoostedTechnologies ORDER BY rowid";
}
}
