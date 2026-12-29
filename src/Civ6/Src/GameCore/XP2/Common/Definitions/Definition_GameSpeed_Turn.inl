#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Turn.h"
namespace GameCore::Definition {
inline const char * GameSpeed_TurnCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GameSpeed_Turns";
}
}
namespace GameCore::Definition {
inline const char * GameSpeed_TurnCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GameSpeedType, MonthIncrement, TurnsPerIncrement FROM GameSpeed_Turns ORDER BY rowid";
}
}
