#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects::Modifiers {

class DynamicModifierComparator {
public:
    // XP2 declaration 0x23318c0
    bool operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::Modifiers::TrackedSubject & objB) const;
    // XP2 declaration 0x23318d0
    bool operator()(const GameEffects::ModifierObjectReference & objA, const GameEffects::Modifiers::TrackedSubject & objB) const;
    // XP2 declaration 0x23318e0
    bool operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::ModifierObjectReference & objB) const;
    // XP2 declaration 0x23318f0
    // DWARF: bool operator()(const GameEffects::ModifierObjectReference & objA, std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const;
    bool operator()(const GameEffects::ModifierObjectReference & objA, xp2::Type<"std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>"> & objB) const;
    // XP2 declaration 0x2331900
    // DWARF: bool operator()(std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, const GameEffects::ModifierObjectReference & objB) const;
    bool operator()(xp2::Type<"std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>"> & objA, const GameEffects::ModifierObjectReference & objB) const;
    // XP2 declaration 0x2331910
    // DWARF: bool operator()(std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const;
    bool operator()(xp2::Type<"std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>"> & objA, xp2::Type<"std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>"> & objB) const;
};

} // namespace xp2::GameEffects::Modifiers
