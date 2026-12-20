#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IDistrictInterface.hpp"
#include "GameEffects/Effects/DistrictEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23694e0
bool DistrictEffect::Remove(GameEffects::DistrictReference district) { return false; }

// Linux XP2 RVA 0x2480e50
DistrictEffect::DistrictEffect() = default;

// Linux XP2 RVA 0x2434260
DistrictEffect::~DistrictEffect() = default;

// Linux XP2 RVA 0x2369460
bool DistrictEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IDistrictInterface>();
    auto* target = subject ? subject->EditDistrict() : nullptr;
    return target && Apply(target);
}

// Linux XP2 RVA 0x23694a0
bool DistrictEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IDistrictInterface>();
    auto* target = subject ? subject->EditDistrict() : nullptr;
    return target && Remove(target);
}

} // namespace GameEffects::Effects
