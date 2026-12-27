#pragma once
#include "GameCore/Definition/AllianceEffectCollectionBuilder.hpp"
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
