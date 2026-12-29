#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllianceEffect.h"
namespace GameCore::Definition {
inline const char * AllianceEffectCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AllianceEffects";
}
}
namespace GameCore::Definition {
inline const char * AllianceEffectCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllianceType, LevelRequirement, ModifierID FROM AllianceEffects ORDER BY rowid";
}
}
