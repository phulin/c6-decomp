#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370e40
bool PlayerEffect::Remove(GameEffects::PlayerReference player) { return false; }

// Linux XP2 RVA 0x2468a90
PlayerEffect::PlayerEffect() = default;

// Linux XP2 RVA 0x2434d00
PlayerEffect::~PlayerEffect() = default;

// Linux XP2 RVA 0x2370dc0
bool PlayerEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IPlayerInterface>();
    auto* target = subject ? subject->EditPlayer() : nullptr;
    return target && Apply(target);
}

// Linux XP2 RVA 0x2370e00
bool PlayerEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IPlayerInterface>();
    auto* target = subject ? subject->EditPlayer() : nullptr;
    return target && Remove(target);
}

} // namespace GameEffects::Effects
