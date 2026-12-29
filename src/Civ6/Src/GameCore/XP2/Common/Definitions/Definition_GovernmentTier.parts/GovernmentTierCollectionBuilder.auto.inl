#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
namespace GameCore::Definition {
inline const char * GovernmentTierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernmentTiers";
}
}
namespace GameCore::Definition {
inline const char * GovernmentTierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Sorting, TierType FROM GovernmentTiers ORDER BY rowid";
}
}
