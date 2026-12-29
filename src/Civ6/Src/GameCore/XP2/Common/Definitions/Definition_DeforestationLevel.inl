#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationLevel.h"
namespace GameCore::Definition {
inline const char * DeforestationLevelCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DeforestationLevels";
}
}
namespace GameCore::Definition {
inline const char * DeforestationLevelCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DeforestationPointsPerTurn, DeforestationType, Description, MaxDeforestationPercent, "
           "Name FROM DeforestationLevels ORDER BY rowid";
}
}
