#pragma once
#include "GameCore/Definition/DeforestationEffectCollectionBuilder.hpp"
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
