#include "GameCore/Definition/UnitCaptureCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2323f90
const char* UnitCaptureCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitCaptures as T1 "
           "inner join Units as T2 on T2.UnitType = T1.CapturedUnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2324020
void UnitCaptureCollectionPropertyBuilder::AssignProperty(
    Unit* row, UnitCaptureReferenceCollection&& value) {
    row->SetCaptureCollection(std::move(value));
}

} // namespace GameCore::Definition
