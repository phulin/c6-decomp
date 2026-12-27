#pragma once
#include "GameCore/Definition/GameSpeed_TurnGameSpeedReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Definition/GameSpeed_Turn.hpp"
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
