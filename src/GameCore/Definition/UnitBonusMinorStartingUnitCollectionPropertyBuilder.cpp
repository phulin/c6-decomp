#include <utility>
#include "GameCore/Definition/UnitBonusMinorStartingUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BonusMinorStartingUnit.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2323f60
const char * UnitBonusMinorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BonusMinorStartingUnits as T1 "
           "inner join Units as T2 on T2.UnitType = T1.Unit "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2323f70
void UnitBonusMinorStartingUnitCollectionPropertyBuilder::AssignProperty(Unit * unit, BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection) {
    unit->SetBonusMinorStartingUnitCollection(std::move(bonusMinorStartingUnitCollection));
}

} // namespace GameCore::Definition
