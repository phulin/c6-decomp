#pragma once
#include "GameCore/Definition/SeasonCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * SeasonCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Seasons";
}
}
namespace GameCore::Definition {
inline const char * SeasonCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, SeasonType FROM Seasons ORDER BY rowid";
}
}
