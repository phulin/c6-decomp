#include "GameCore/Definition/CivicRandomCostCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/CivicRandomCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2289670
const char * CivicRandomCostCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join CivicRandomCosts as T2 on T2.CivicType = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22896b0
void CivicRandomCostCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicRandomCost * row, const GameCore::Definition::Civic * value) {
    row->SetCivicReference(value);
}

} // namespace GameCore::Definition
