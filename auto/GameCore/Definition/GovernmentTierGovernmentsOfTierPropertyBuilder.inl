#pragma once
#include "GameCore/Definition/GovernmentTierGovernmentsOfTierPropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
namespace GameCore::Definition {
inline const char * GovernmentTierGovernmentsOfTierPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governments as T1 "
           "inner join GovernmentTiers as T2 on T2.TierType = T1.Tier "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void GovernmentTierGovernmentsOfTierPropertyBuilder::AssignProperty(GovernmentTier * governmentTier, GovernmentReferenceCollection && governmentsOfTier) {
    governmentTier->SetGovernmentsOfTier(std::move(governmentsOfTier));
}
}
