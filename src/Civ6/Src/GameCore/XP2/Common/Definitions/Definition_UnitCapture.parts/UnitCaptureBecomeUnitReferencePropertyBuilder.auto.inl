#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.parts/UnitCaptureBecomeUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.h"
namespace GameCore::Definition {
inline const char * UnitCaptureBecomeUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join UnitCaptures as T2 on T2.BecomesUnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void UnitCaptureBecomeUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCapture * row, const GameCore::Definition::Unit * value) {
    row->SetBecomeUnitReference(value);
}
}
