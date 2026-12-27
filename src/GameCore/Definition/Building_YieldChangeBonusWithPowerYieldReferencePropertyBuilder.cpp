#include "GameCore/Definition/Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2287c20
const char * Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Building_YieldChangesBonusWithPower as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2287c60
void Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldChangeBonusWithPower * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

} // namespace GameCore::Definition
