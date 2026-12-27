#pragma once
#include "GameCore/Definition/LoyaltyLevelCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * LoyaltyLevelCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from LoyaltyLevels";
}
}
namespace GameCore::Definition {
inline const char * LoyaltyLevelCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, GrowthChange, IdentityChange, LoyaltyLevelType, LoyaltyMax, LoyaltyMin, "
           "Name, YieldChange FROM LoyaltyLevels ORDER BY rowid";
}
}
