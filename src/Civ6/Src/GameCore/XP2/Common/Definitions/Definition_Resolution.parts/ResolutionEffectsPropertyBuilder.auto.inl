#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionEffectsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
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
