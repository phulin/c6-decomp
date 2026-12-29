#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
namespace GameCore::Definition {
inline const char * ResolutionEffectCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ResolutionEffects";
}
}
namespace GameCore::Definition {
inline const char * ResolutionEffectCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ModifierId, ResolutionEffectId, ResolutionType, WhichEffect FROM ResolutionEffects "
           "ORDER BY rowid";
}
}
