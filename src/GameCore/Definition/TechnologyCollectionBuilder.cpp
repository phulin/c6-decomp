#include "GameCore/Definition/TechnologyCollectionBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22198c0
const char* TechnologyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Technologies";
}

// Linux XP2 RVA 0x22198d0
const char* TechnologyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, BarbarianFree, Cost, Critical, Description, EmbarkAll, EmbarkUnitType, "
           "EraType, Name, Repeatable, TechnologyType, UITreeRow FROM Technologies ORDER BY rowid";
}

} // namespace GameCore::Definition
