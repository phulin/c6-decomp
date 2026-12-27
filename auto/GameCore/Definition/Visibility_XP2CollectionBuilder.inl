#pragma once
#include "GameCore/Definition/Visibility_XP2CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Visibility_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Visibilities_XP2";
}
}
namespace GameCore::Definition {
inline const char * Visibility_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EspionageViewAll, EspionageViewCapital, VisibilityType FROM Visibilities_XP2 ORDER BY "
           "rowid";
}
}
