#include "GameCore/Definition/AiBuildSpecializationYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2282e80
const char * AiBuildSpecializationYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join AiBuildSpecializations as T2 on T2.BuildingYield = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2282e90
void AiBuildSpecializationYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiBuildSpecialization * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

} // namespace GameCore::Definition
