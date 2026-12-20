#include <utility>
#include "GameCore/Definition/GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GameSpeed_Duration.hpp"
#include "GameCore/Definition/GameSpeed_Scaling.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2294180
const char * GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GameSpeed_Durations as T1 "
           "inner join GameSpeed_Scalings as T2 on T2.GameSpeedScalingType = T1.GameSpeedScalingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2294230
void GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::AssignProperty(GameSpeed_Scaling * gameSpeed_Scaling, GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection) {
    gameSpeed_Scaling->SetGameSpeedDurationCollection(std::move(gameSpeedDurationCollection));
}

} // namespace GameCore::Definition
