#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/Effects/GameEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369900
bool GameEffect::Remove(GameEffects::GameReference game) { return false; }

// Linux XP2 RVA 0x248d020
GameEffect::GameEffect() = default;

// Linux XP2 RVA 0x2434320
GameEffect::~GameEffect() = default;

// Linux XP2 RVA 0x2369880
bool GameEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IGameInterface>();
    auto* target = subject ? subject->EditGame() : nullptr;
    return target && Apply(target);
}

// Linux XP2 RVA 0x23698c0
bool GameEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IGameInterface>();
    auto* target = subject ? subject->EditGame() : nullptr;
    return target && Remove(target);
}

} // namespace GameEffects::Effects
