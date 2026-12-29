#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.h"
namespace GameCore::Definition {
inline const char * EmergencyRewardCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyRewards";
}
}
namespace GameCore::Definition {
inline const char * EmergencyRewardCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BottomTier, Description, EmergencyType, FirstPlace, ModifierID, OnSuccess, TopTier "
           "FROM EmergencyRewards ORDER BY rowid";
}
}
