#include <utility>
#include "GameCore/Definition/GameSpeedGameSpeedTurnCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Definition/GameSpeed_Turn.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2293e00
const char * GameSpeedGameSpeedTurnCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GameSpeed_Turns as T1 "
           "inner join GameSpeeds as T2 on T2.GameSpeedType = T1.GameSpeedType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2293e90
void GameSpeedGameSpeedTurnCollectionPropertyBuilder::AssignProperty(GameSpeed * gameSpeed, GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection) {
    gameSpeed->SetGameSpeedTurnCollection(std::move(gameSpeedTurnCollection));
}

} // namespace GameCore::Definition
