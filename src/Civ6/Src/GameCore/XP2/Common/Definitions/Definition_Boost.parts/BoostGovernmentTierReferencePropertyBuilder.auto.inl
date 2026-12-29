#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostGovernmentTierReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
namespace GameCore::Definition {
inline const char * BoostGovernmentTierReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernmentTiers as T1 "
           "inner join Boosts as T2 on T2.GovernmentTierType = T1.TierType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BoostGovernmentTierReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::GovernmentTier * value) {
    row->SetGovernmentTierReference(value);
}
}
