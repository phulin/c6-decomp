#include <utility>
#include "GameCore/Definition/GameSpeedGameSpeedScalingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Definition/GameSpeed_Scaling.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2293a50
const char * GameSpeedGameSpeedScalingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GameSpeed_Scalings as T1 "
           "inner join GameSpeeds as T2 on T2.GameSpeedType = T1.GameSpeedType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2293b10
void GameSpeedGameSpeedScalingCollectionPropertyBuilder::AssignProperty(GameSpeed * gameSpeed, GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection) {
    gameSpeed->SetGameSpeedScalingCollection(std::move(gameSpeedScalingCollection));
}

} // namespace GameCore::Definition
