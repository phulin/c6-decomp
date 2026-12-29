#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationEffect.h"
namespace GameCore::Definition {
inline const char * DeforestationEffectCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DeforestationEffects";
}
}
namespace GameCore::Definition {
inline const char * DeforestationEffectCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CO2PercentModifier, DeforestationEffectType, MaxAverageDeforestation, Name FROM "
           "DeforestationEffects ORDER BY rowid";
}
}
