#include "GameCore/Definition/CivicCollectionBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef520
const char * CivicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Civics";
}

// Linux XP2 RVA 0x21ef530
const char * CivicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, BarbarianFree, CivicType, Cost, Description, EmbarkAll, EmbarkUnitType, "
           "EraType, Name, Repeatable, UITreeRow FROM Civics ORDER BY rowid";
}

} // namespace GameCore::Definition
