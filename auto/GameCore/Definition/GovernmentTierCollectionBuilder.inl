#pragma once
#include "GameCore/Definition/GovernmentTierCollectionBuilder.hpp"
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
