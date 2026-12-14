#include "GameCore/Definition/GameSpeed_TurnGameSpeedReferencePropertyBuilder.hpp"
#include "GameCore/Definition/game_speed_turn.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2294520
const char* GameSpeed_TurnGameSpeedReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GameSpeeds as T1 "
           "inner join GameSpeed_Turns as T2 on T2.GameSpeedType = T1.GameSpeedType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22945a0
void GameSpeed_TurnGameSpeedReferencePropertyBuilder::AssignProperty(
    GameSpeed_Turn* row, const GameSpeed* value) {
    row->SetGameSpeedReference(value);
}

} // namespace GameCore::Definition
