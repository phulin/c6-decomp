#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/Effects/GameEffect.hpp"
#include "au/GameEffects/Effects/GameEffect.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369900
bool GameEffect::Remove(GameEffects::GameReference game) { return false; }


// Linux XP2 RVA 0x2369880
bool GameEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IGameInterface>();
    auto* target = subject ? subject->EditGame() : nullptr;
    if (target) return Apply(target);
    return false;
}

// Linux XP2 RVA 0x23698c0
bool GameEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IGameInterface>();
    auto* target = subject ? subject->EditGame() : nullptr;
    if (target) return Remove(target);
    return false;
}

} // namespace GameEffects::Effects
