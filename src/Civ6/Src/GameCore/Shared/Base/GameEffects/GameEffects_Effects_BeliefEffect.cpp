#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_BeliefEffect.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235e8b0
bool BeliefEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IBeliefInterface>();
    if (subject) return Apply(subject->GetBelief());
    return false;
}

// Linux XP2 RVA 0x235e8f0
bool BeliefEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IBeliefInterface>();
    if (!subject) return false;
    return Remove(subject->GetBelief());
}

// Linux XP2 RVA 0x235e930
bool BeliefEffect::Remove(GameEffects::BeliefReference player) { return false; }

} // namespace GameEffects::Effects
