#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.parts/MajorStartingUnitUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
namespace GameCore::Definition {
inline const char * MajorStartingUnitUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join MajorStartingUnits as T2 on T2.Unit = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void MajorStartingUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::MajorStartingUnit * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}
}
