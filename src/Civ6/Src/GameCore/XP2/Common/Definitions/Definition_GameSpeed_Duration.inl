#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Duration.h"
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
