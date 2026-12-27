#pragma once
#include "GameCore/Definition/ResolutionEffectsPropertyBuilder.hpp"
#include "GameCore/Definition/Resolution.hpp"
namespace GameCore::Definition {
inline const char * ResolutionEffectsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ResolutionEffects as T1 "
           "inner join Resolutions as T2 on T2.ResolutionType = T1.ResolutionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ResolutionEffectsPropertyBuilder::AssignProperty(Resolution * resolution, ResolutionEffectReferenceCollection && effects) {
    resolution->SetEffects(std::move(effects));
}
}
