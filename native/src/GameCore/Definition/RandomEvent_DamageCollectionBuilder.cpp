#include "GameCore/Definition/RandomEvent_DamageCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Damage.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208f80
const char * RandomEvent_DamageCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Damages";
}

// Linux XP2 RVA 0x2208f90
const char * RandomEvent_DamageCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CoastalLowlandPercentage, DamageType, ExtraRangePercentage, FalloutDuration, MaxHP, "
           "MaxTurn, MinHP, MinTurn, Percentage, RandomEventType FROM RandomEvent_Damages ORDER BY rowid";
}

} // namespace GameCore::Definition
