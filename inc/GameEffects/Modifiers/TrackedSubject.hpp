#pragma once

#include "Libraries.hpp"

namespace GameEffects::Modifiers { class DynamicModifier; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/RequirementSetReference.hpp"

namespace GameEffects::Modifiers {

class TrackedSubject {
public:
    GameEffects::ModifierObjectReference Subject;
    GameCore::Message::Handle SubjectDestroyedEventHandle;
    GameEffects::RequirementSetReference RequirementSet;
    GameCore::Message::Handle RequirementSetOnChangedHandle;
    bool EffectApplied;
    bool Ignored;
    // XP2 declaration 0x23315c0
    TrackedSubject(GameEffects::Modifiers::DynamicModifier * modifier, GameEffects::ModifierObjectReference subject);
    // XP2 declaration 0x23316e0
    TrackedSubject(GameEffects::Modifiers::TrackedSubject && rhs);
    TrackedSubject(const GameEffects::Modifiers::TrackedSubject &);
    // XP2 declaration 0x2331780
    ~TrackedSubject();
};

} // namespace GameEffects::Modifiers
