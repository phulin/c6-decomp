#pragma once
#include "GameCore/Definition/StartingBoostedTechnologyCollectionBuilder.hpp"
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
