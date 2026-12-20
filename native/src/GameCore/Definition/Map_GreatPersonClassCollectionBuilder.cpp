#include "GameCore/Definition/Map_GreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202570
const char * Map_GreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Map_GreatPersonClasses";
}

// Linux XP2 RVA 0x2202580
const char * Map_GreatPersonClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatPersonClassType, MapSizeType, MaxWorldInstances FROM Map_GreatPersonClasses ORDER"
           " BY rowid";
}

} // namespace GameCore::Definition
