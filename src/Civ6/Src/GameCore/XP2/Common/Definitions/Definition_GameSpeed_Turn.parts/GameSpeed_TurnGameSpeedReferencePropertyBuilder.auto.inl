#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Turn.parts/GameSpeed_TurnGameSpeedReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Turn.h"
namespace GameCore::Definition {
inline const char * GameSpeed_TurnGameSpeedReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GameSpeeds as T1 "
           "inner join GameSpeed_Turns as T2 on T2.GameSpeedType = T1.GameSpeedType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void GameSpeed_TurnGameSpeedReferencePropertyBuilder::AssignProperty(GameCore::Definition::GameSpeed_Turn * row, const GameCore::Definition::GameSpeed * value) {
    row->SetGameSpeedReference(value);
}
}
