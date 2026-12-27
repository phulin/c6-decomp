#pragma once
#include "GameCore/Definition/WMDCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * WMDCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from WMDs";
}
}
namespace GameCore::Definition {
inline const char * WMDCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AffectBuildings, AffectImprovements, AffectPopulation, AffectResources, AffectRoutes, "
           "AffectUnits, BlastRadius, FalloutDuration, ICBMStrikeRange, Maintenance, Name, WeaponType FROM WMDs "
           "ORDER BY rowid";
}
}
