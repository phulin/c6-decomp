#pragma once
#include "GameCore/Definition/BoostCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * BoostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Boosts";
}
}
namespace GameCore::Definition {
inline const char * BoostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Boost, BoostClass, BoostID, BoostingCivicType, BoostingTechType, BuildingType, "
           "CivicType, DistrictType, GovernmentSlotType, GovernmentTierType, ImprovementType, NumItems, "
           "RequirementSetId, RequiresResource, ResourceType, TechnologyType, TriggerDescription, TriggerId, "
           "TriggerLongDescription, Unit1Type, Unit2Type FROM Boosts ORDER BY rowid";
}
}
