#include <utility>
#include "GameCore/Definition/UnitMajorStartingUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2324310
const char * UnitMajorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from MajorStartingUnits as T1 "
           "inner join Units as T2 on T2.UnitType = T1.Unit "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2324320
void UnitMajorStartingUnitCollectionPropertyBuilder::AssignProperty(Unit * unit, MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    unit->SetMajorStartingUnitCollection(std::move(majorStartingUnitCollection));
}

} // namespace GameCore::Definition
