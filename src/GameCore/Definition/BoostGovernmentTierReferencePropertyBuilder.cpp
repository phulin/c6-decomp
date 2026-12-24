#include "GameCore/Definition/BoostGovernmentTierReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22843e0
const char * BoostGovernmentTierReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernmentTiers as T1 "
           "inner join Boosts as T2 on T2.GovernmentTierType = T1.TierType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2284440
void BoostGovernmentTierReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::GovernmentTier * value) {
    row->SetGovernmentTierReference(value);
}

} // namespace GameCore::Definition
