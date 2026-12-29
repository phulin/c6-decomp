#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.h"
namespace GameCore::Definition {
inline const char * Feature_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Features_XP2";
}
}
namespace GameCore::Definition {
inline const char * Feature_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Eruptable, FeatureType, ValidDistrictPlacement, ValidForReplacement, "
           "ValidWonderPlacement, Volcano FROM Features_XP2 ORDER BY rowid";
}
}
