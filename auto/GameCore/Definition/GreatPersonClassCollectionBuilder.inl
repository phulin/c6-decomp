#pragma once
#include "GameCore/Definition/GreatPersonClassCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatPersonClasses";
}
}
namespace GameCore::Definition {
inline const char * GreatPersonClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActionIcon, AvailableInTimeline, DistrictType, GenerateDuplicateIndividuals, "
           "GreatPersonClassType, IconString, MaxPlayerInstances, Name, PseudoYieldType, UnitType FROM "
           "GreatPersonClasses ORDER BY rowid";
}
}
