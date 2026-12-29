#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
namespace GameCore::Definition {
inline const char * Unit_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Units_XP2";
}
}
namespace GameCore::Definition {
inline const char * Unit_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CanCauseDisasters, CanEarnExperience, CanFormMilitaryFormation, CanSacrificeUnits, "
           "MajorCivOnly, ResourceCost, ResourceMaintenanceAmount, ResourceMaintenanceType, TourismBomb, "
           "TourismBombPossible, UnitType FROM Units_XP2 ORDER BY rowid";
}
}
