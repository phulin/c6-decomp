#include "GameCore/Definition/Resource_SeaLuxuryCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_SeaLuxury.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216230
const char * Resource_SeaLuxuryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_SeaLuxuries";
}

// Linux XP2 RVA 0x2216240
const char * Resource_SeaLuxuryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Duel, Huge, Large, MapArgument, Small, Standard, Tiny FROM Resource_SeaLuxuries ORDER "
           "BY rowid";
}

} // namespace GameCore::Definition
