#pragma once
#include "GameCore/Definition/Unit_XP2CollectionBuilder.hpp"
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
