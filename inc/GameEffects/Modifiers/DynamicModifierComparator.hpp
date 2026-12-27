#pragma once

#include "Libraries.hpp"

namespace GameEffects { class IModifierObject; }
namespace GameEffects::Modifiers { class TrackedSubject; }

#include "GameEffects/ModifierObjectReference.hpp"

namespace GameEffects::Modifiers {

class DynamicModifierComparator {
public:
    // XP2 declaration 0x2331890
    bool operator()(const GameEffects::ModifierObjectReference & a, const GameEffects::ModifierObjectReference & b) const;
    // XP2 declaration 0x23318c0
    bool operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::Modifiers::TrackedSubject & objB) const;
    // XP2 declaration 0x23318d0
    bool operator()(const GameEffects::ModifierObjectReference & objA, const GameEffects::Modifiers::TrackedSubject & objB) const;
    // XP2 declaration 0x23318e0
    bool operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::ModifierObjectReference & objB) const;
    // XP2 declaration 0x23318f0
    bool operator()(const GameEffects::ModifierObjectReference & objA, std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const;
    // XP2 declaration 0x2331900
    bool operator()(std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, const GameEffects::ModifierObjectReference & objB) const;
    // XP2 declaration 0x2331910
    bool operator()(std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const;
};

} // namespace GameEffects::Modifiers
