#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Scaling.parts/GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Scaling.h"
namespace GameCore::Definition {
inline const char * GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GameSpeed_Durations as T1 "
           "inner join GameSpeed_Scalings as T2 on T2.GameSpeedScalingType = T1.GameSpeedScalingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::AssignProperty(GameSpeed_Scaling * gameSpeed_Scaling, GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection) {
    gameSpeed_Scaling->SetGameSpeedDurationCollection(std::move(gameSpeedDurationCollection));
}
}
