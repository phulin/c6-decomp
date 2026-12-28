#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/Effects/CityEffect.hpp"
#include "au/GameEffects/Effects/CityEffect.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235ebc0
bool CityEffect::Remove(GameEffects::CityReference city) { return false; }


// Linux XP2 RVA 0x235eb40
bool CityEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<ICityInterface>();
    auto* target = subject ? subject->EditCity() : nullptr;
    if (target) return Apply(target);
    return false;
}

// Linux XP2 RVA 0x235eb80
bool CityEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<ICityInterface>();
    auto* target = subject ? subject->EditCity() : nullptr;
    if (target) return Remove(target);
    return false;
}

} // namespace GameEffects::Effects
