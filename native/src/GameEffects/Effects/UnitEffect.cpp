#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371c60
bool UnitEffect::Remove(GameEffects::UnitReference unit) { return false; }

// Linux XP2 RVA 0x2424860
UnitEffect::UnitEffect() = default;

// Linux XP2 RVA 0x2434e30
UnitEffect::~UnitEffect() = default;

// Linux XP2 RVA 0x2371be0
bool UnitEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IUnitInterface>();
    auto* target = subject ? subject->EditUnit() : nullptr;
    return target && Apply(target);
}

// Linux XP2 RVA 0x2371c20
bool UnitEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IUnitInterface>();
    auto* target = subject ? subject->EditUnit() : nullptr;
    return target && Remove(target);
}

} // namespace GameEffects::Effects
