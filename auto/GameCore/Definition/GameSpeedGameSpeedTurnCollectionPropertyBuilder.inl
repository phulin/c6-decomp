#pragma once
#include "GameCore/Definition/GameSpeedGameSpeedTurnCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GameSpeed.hpp"
namespace GameCore::Definition {
inline const char * GameSpeedGameSpeedTurnCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GameSpeed_Turns as T1 "
           "inner join GameSpeeds as T2 on T2.GameSpeedType = T1.GameSpeedType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void GameSpeedGameSpeedTurnCollectionPropertyBuilder::AssignProperty(GameSpeed * gameSpeed, GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection) {
    gameSpeed->SetGameSpeedTurnCollection(std::move(gameSpeedTurnCollection));
}
}
