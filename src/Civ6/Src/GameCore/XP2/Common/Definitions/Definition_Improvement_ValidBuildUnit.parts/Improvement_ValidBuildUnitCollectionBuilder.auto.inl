#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
namespace GameCore::Definition {
inline const char * Improvement_ValidBuildUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidBuildUnits";
}
}
namespace GameCore::Definition {
inline const char * Improvement_ValidBuildUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ConsumesCharge, ImprovementType, UnitType, ValidRepairOnly FROM "
           "Improvement_ValidBuildUnits ORDER BY rowid";
}
}
