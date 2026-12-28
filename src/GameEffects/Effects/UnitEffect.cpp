#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "au/GameEffects/Effects/UnitEffect.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371c60
bool UnitEffect::Remove(GameEffects::UnitReference unit) { return false; }



// Linux XP2 RVA 0x2371be0
bool UnitEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IUnitInterface>();
    auto* target = subject ? subject->EditUnit() : nullptr;
    if (target) return Apply(target);
    return false;
}

// Linux XP2 RVA 0x2371c20
bool UnitEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IUnitInterface>();
    auto* target = subject ? subject->EditUnit() : nullptr;
    if (target) return Remove(target);
    return false;
}

} // namespace GameEffects::Effects
