#pragma once
#include "GameCore/Definition/UnitCaptureCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
namespace GameCore::Definition {
inline const char * UnitCaptureCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitCaptures as T1 "
           "inner join Units as T2 on T2.UnitType = T1.CapturedUnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void UnitCaptureCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitCaptureReferenceCollection && captureCollection) {
    unit->SetCaptureCollection(std::move(captureCollection));
}
}
