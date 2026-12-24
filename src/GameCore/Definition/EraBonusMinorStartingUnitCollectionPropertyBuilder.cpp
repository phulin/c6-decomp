#include <utility>
#include "GameCore/Definition/EraBonusMinorStartingUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BonusMinorStartingUnit.hpp"
#include "GameCore/Definition/Era.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2290c40
const char * EraBonusMinorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BonusMinorStartingUnits as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2290cf0
void EraBonusMinorStartingUnitCollectionPropertyBuilder::AssignProperty(Era * era, BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection) {
    era->SetBonusMinorStartingUnitCollection(std::move(bonusMinorStartingUnitCollection));
}

} // namespace GameCore::Definition
