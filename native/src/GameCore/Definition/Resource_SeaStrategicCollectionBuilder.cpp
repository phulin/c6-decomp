#include "GameCore/Definition/Resource_SeaStrategicCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_SeaStrategic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22164e0
const char * Resource_SeaStrategicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_SeaStrategics";
}

// Linux XP2 RVA 0x22164f0
const char * Resource_SeaStrategicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Duel, Huge, Large, MapArgument, Small, Standard, Tiny FROM Resource_SeaStrategics "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
