#include "GameCore/Definition/BoostCollectionBuilder.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ebf90
const char * BoostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Boosts";
}

// Linux XP2 RVA 0x21ebfa0
const char * BoostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Boost, BoostClass, BoostID, BoostingCivicType, BoostingTechType, BuildingType, "
           "CivicType, DistrictType, GovernmentSlotType, GovernmentTierType, ImprovementType, NumItems, "
           "RequirementSetId, RequiresResource, ResourceType, TechnologyType, TriggerDescription, TriggerId, "
           "TriggerLongDescription, Unit1Type, Unit2Type FROM Boosts ORDER BY rowid";
}

} // namespace GameCore::Definition
