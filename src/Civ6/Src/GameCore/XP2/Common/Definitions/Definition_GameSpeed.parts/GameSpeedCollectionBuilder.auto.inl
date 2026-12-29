#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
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
