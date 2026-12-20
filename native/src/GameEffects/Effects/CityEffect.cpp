#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235ebc0
bool CityEffect::Remove(GameEffects::CityReference city) { return false; }

// Linux XP2 RVA 0x2468510
CityEffect::CityEffect() = default;

// Linux XP2 RVA 0x2433b90
CityEffect::~CityEffect() = default;

// Linux XP2 RVA 0x235eb40
bool CityEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<ICityInterface>();
    auto* target = subject ? subject->EditCity() : nullptr;
    return target && Apply(target);
}

// Linux XP2 RVA 0x235eb80
bool CityEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<ICityInterface>();
    auto* target = subject ? subject->EditCity() : nullptr;
    return target && Remove(target);
}

} // namespace GameEffects::Effects
