#pragma once
#include "GameCore/Definition/GameSpeed_DurationCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GameSpeed_DurationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GameSpeed_Durations";
}
}
namespace GameCore::Definition {
inline const char * GameSpeed_DurationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GameSpeedScalingType, NumberOfTurnsOnStandard, NumberOfTurnsScaled FROM "
           "GameSpeed_Durations ORDER BY rowid";
}
}
