#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.h"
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
