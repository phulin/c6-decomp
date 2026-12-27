#pragma once
#include "GameCore/Definition/Resource_SeaLuxuryCollectionBuilder.hpp"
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
