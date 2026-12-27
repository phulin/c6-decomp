#pragma once
#include "GameCore/Definition/Building_GreatWorkCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Building_GreatWorkCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_GreatWorks";
}
}
namespace GameCore::Definition {
inline const char * Building_GreatWorkCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, GreatWorkSlotType, NonUniquePersonTourism, NonUniquePersonYield, "
           "NumSlots, ThemingBonusDescription, ThemingSameEras, ThemingSameObjectType, ThemingTourismMultiplier,"
           " ThemingUniqueCivs, ThemingUniquePerson, ThemingYieldMultiplier FROM Building_GreatWorks ORDER BY "
           "rowid";
}
}
