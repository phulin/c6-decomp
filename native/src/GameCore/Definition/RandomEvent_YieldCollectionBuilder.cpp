#include "GameCore/Definition/RandomEvent_YieldCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209ed0
const char * RandomEvent_YieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Yields";
}

// Linux XP2 RVA 0x2209ee0
const char * RandomEvent_YieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Amount, FeatureType, Percentage, RandomEventType, ReplaceFeature, Turn, YieldType FROM"
           " RandomEvent_Yields ORDER BY rowid";
}

} // namespace GameCore::Definition
