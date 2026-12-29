#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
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
