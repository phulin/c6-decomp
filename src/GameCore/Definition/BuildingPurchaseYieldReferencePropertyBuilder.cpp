#include "GameCore/Definition/BuildingPurchaseYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2285870
const char * BuildingPurchaseYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Buildings as T2 on T2.PurchaseYield = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2285880
void BuildingPurchaseYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Yield * value) {
    row->SetPurchaseYieldReference(value);
}

} // namespace GameCore::Definition
