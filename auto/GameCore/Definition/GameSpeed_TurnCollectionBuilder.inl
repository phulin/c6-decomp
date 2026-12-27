#pragma once
#include "GameCore/Definition/GameSpeed_TurnCollectionBuilder.hpp"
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
