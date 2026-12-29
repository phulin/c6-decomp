#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility_XP2.h"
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
