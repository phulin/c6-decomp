#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IBeliefInterface.hpp"
#include "GameEffects/Effects/BeliefEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235e930
bool BeliefEffect::Remove(GameEffects::BeliefReference player) { return false; }

// Linux XP2 RVA 0x246b030
BeliefEffect::BeliefEffect() = default;

// Linux XP2 RVA 0x2433b60
BeliefEffect::~BeliefEffect() = default;

// Linux XP2 RVA 0x235e8b0
bool BeliefEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IBeliefInterface>();
    return subject && Apply(subject->GetBelief());
}

// Linux XP2 RVA 0x235e8f0
bool BeliefEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IBeliefInterface>();
    return subject && Remove(subject->GetBelief());
}

} // namespace GameEffects::Effects
