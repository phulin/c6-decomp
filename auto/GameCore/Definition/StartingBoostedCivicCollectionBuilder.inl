#pragma once
#include "GameCore/Definition/StartingBoostedCivicCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * StartingBoostedCivicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingBoostedCivics";
}
}
namespace GameCore::Definition {
inline const char * StartingBoostedCivicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Civic, Era FROM StartingBoostedCivics ORDER BY rowid";
}
}
