#pragma once
#include "GameCore/Definition/GameSpeed_ScalingCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GameSpeed_ScalingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GameSpeed_Scalings";
}
}
namespace GameCore::Definition {
inline const char * GameSpeed_ScalingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DefaultCostMultiplier, GameSpeedScalingType, GameSpeedType, ScalingType FROM "
           "GameSpeed_Scalings ORDER BY rowid";
}
}
