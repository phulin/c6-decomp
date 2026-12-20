#include "GameCore/Definition/GreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc570
const char * GreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatPersonClasses";
}

// Linux XP2 RVA 0x21fc580
const char * GreatPersonClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActionIcon, AvailableInTimeline, DistrictType, GenerateDuplicateIndividuals, "
           "GreatPersonClassType, IconString, MaxPlayerInstances, Name, PseudoYieldType, UnitType FROM "
           "GreatPersonClasses ORDER BY rowid";
}

} // namespace GameCore::Definition
