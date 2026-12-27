#pragma once
#include "GameCore/Definition/GameSpeedCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GameSpeedCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GameSpeeds";
}
}
namespace GameCore::Definition {
inline const char * GameSpeedCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicUnlockMaxCost, CivicUnlockMinCost, CivicUnlockPerTurnDrop, CostMultiplier, "
           "Description, GameSpeedType, Name FROM GameSpeeds ORDER BY rowid";
}
}
