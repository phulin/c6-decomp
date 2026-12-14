#include "GameCore/Definition/GovernmentTierGovernmentsOfTierPropertyBuilder.hpp"
#include "GameCore/Definition/government_tier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2294dd0
const char* GovernmentTierGovernmentsOfTierPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governments as T1 "
           "inner join GovernmentTiers as T2 on T2.TierType = T1.Tier "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2294e00
void GovernmentTierGovernmentsOfTierPropertyBuilder::AssignProperty(
    GovernmentTier* row, GovernmentReferenceCollection&& value) {
    row->SetGovernmentsOfTier(std::move(value));
}

} // namespace GameCore::Definition
