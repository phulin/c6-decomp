#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_SeaLuxury.h"
namespace GameCore::Definition {
inline const char * Resource_SeaLuxuryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_SeaLuxuries";
}
}
namespace GameCore::Definition {
inline const char * Resource_SeaLuxuryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Duel, Huge, Large, MapArgument, Small, Standard, Tiny FROM Resource_SeaLuxuries ORDER "
           "BY rowid";
}
}
