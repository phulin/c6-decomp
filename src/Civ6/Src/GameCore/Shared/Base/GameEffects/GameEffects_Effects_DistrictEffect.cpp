#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_DistrictEffect.h"
#include "au/GameEffects/Effects/DistrictEffect.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23694e0
bool DistrictEffect::Remove(GameEffects::DistrictReference district) { return false; }

// Linux XP2 RVA 0x2369460
bool DistrictEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IDistrictInterface>();
    auto* target = subject ? subject->EditDistrict() : nullptr;
    if (target) return Apply(target);
    return false;
}

// Linux XP2 RVA 0x23694a0
bool DistrictEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IDistrictInterface>();
    auto* target = subject ? subject->EditDistrict() : nullptr;
    if (target) return Remove(target);
    return false;
}

} // namespace GameEffects::Effects
