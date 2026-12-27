#include "GameCore/Definition/TechnologyRandomCostTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/TechnologyRandomCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23227e0
const char * TechnologyRandomCostTechnologyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join TechnologyRandomCosts as T2 on T2.TechnologyType = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2322800
void TechnologyRandomCostTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::TechnologyRandomCost * row, const GameCore::Definition::Technology * value) {
    row->SetTechnologyReference(value);
}

} // namespace GameCore::Definition
