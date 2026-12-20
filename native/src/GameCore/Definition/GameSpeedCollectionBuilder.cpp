#include "GameCore/Definition/GameSpeedCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeed.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9ce0
const char * GameSpeedCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GameSpeeds";
}

// Linux XP2 RVA 0x21f9cf0
const char * GameSpeedCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicUnlockMaxCost, CivicUnlockMinCost, CivicUnlockPerTurnDrop, CostMultiplier, "
           "Description, GameSpeedType, Name FROM GameSpeeds ORDER BY rowid";
}

} // namespace GameCore::Definition
