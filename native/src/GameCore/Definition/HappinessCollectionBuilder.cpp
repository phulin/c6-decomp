#include "GameCore/Definition/HappinessCollectionBuilder.hpp"
#include "GameCore/Definition/Happiness.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe660
const char * HappinessCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Happinesses";
}

// Linux XP2 RVA 0x21fe670
const char * HappinessCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GrowthModifier, HappinessType, MaximumAmenityScore, MinimumAmenityScore, Name, "
           "NonFoodYieldModifier, RebellionPoints FROM Happinesses ORDER BY rowid";
}

} // namespace GameCore::Definition
