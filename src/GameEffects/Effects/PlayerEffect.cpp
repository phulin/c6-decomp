#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "au/GameEffects/Effects/PlayerEffect.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370e40
bool PlayerEffect::Remove(GameEffects::PlayerReference player) { return false; }


// Linux XP2 RVA 0x2370dc0
bool PlayerEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IPlayerInterface>();
    auto* target = subject ? subject->EditPlayer() : nullptr;
    if (target) return Apply(target);
    return false;
}

// Linux XP2 RVA 0x2370e00
bool PlayerEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IPlayerInterface>();
    auto* target = subject ? subject->EditPlayer() : nullptr;
    if (target) return Remove(target);
    return false;
}

} // namespace GameEffects::Effects
