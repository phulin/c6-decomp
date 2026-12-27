#pragma once
#include "GameCore/Definition/ResolutionEffectCollectionBuilder.hpp"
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
