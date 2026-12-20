#include <utility>
#include "GameCore/Definition/ResolutionEffectsPropertyBuilder.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f4f0
const char * ResolutionEffectsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ResolutionEffects as T1 "
           "inner join Resolutions as T2 on T2.ResolutionType = T1.ResolutionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x231f580
void ResolutionEffectsPropertyBuilder::AssignProperty(Resolution * resolution, ResolutionEffectReferenceCollection && effects) {
    resolution->SetEffects(std::move(effects));
}

} // namespace GameCore::Definition
