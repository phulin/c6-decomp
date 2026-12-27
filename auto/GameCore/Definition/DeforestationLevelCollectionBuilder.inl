#pragma once
#include "GameCore/Definition/DeforestationLevelCollectionBuilder.hpp"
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
