#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.parts/Unit_BuildingPrereqUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.h"
namespace GameCore::Definition {
inline const char * Unit_BuildingPrereqUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Unit_BuildingPrereqs as T2 on T2.Unit = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Unit_BuildingPrereqUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_BuildingPrereq * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}
}
