#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Modifiers/TrackedSubject.cpp.h"

#include <utility>

namespace GameEffects::Modifiers {

// Linux XP2 RVA 0x23315c0
TrackedSubject::TrackedSubject(GameEffects::Modifiers::DynamicModifier * modifier,
                               GameEffects::ModifierObjectReference subject)
    : Subject(std::move(subject)), EffectApplied(false), Ignored(false) {
    if (Subject) {
        SubjectDestroyedEventHandle = Subject->GetOnDestroyed().Subscribe(
            // Linux XP2 RVA 0x23f9300
            [modifier](const GameEffects::ModifierObjectReference & target) {
                modifier->DynamicModifier::ObjectDestroyed(target);
            });
    }
}

// Linux XP2 RVA 0x23316e0
TrackedSubject::TrackedSubject(GameEffects::Modifiers::TrackedSubject && rhs)
    : Subject(std::move(rhs.Subject)),
      SubjectDestroyedEventHandle(std::move(rhs.SubjectDestroyedEventHandle)),
      RequirementSet(std::move(rhs.RequirementSet)),
      RequirementSetOnChangedHandle(std::move(rhs.RequirementSetOnChangedHandle)),
      EffectApplied(rhs.EffectApplied),
      Ignored(rhs.Ignored) {}

// Linux XP2 RVA 0x2331780
TrackedSubject::~TrackedSubject() {
    SubjectDestroyedEventHandle.Unsubscribe();
    RequirementSetOnChangedHandle.Unsubscribe();
    RequirementSet = GameEffects::RequirementSetReference();
    Subject = GameEffects::ModifierObjectReference();
}

} // namespace GameEffects::Modifiers
