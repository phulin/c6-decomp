#include "xp2/GameEffects/Modifiers/DynamicModifierComparator.hpp"

namespace xp2::GameEffects::Modifiers {

// XP2 pending 0x23318c0
bool DynamicModifierComparator::operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::Modifiers::TrackedSubject & objB) const {
    /* XP2 assembly
    0x23318c0: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    xp2::unimplemented(0x23318c0);
}

// XP2 pending 0x23318d0
bool DynamicModifierComparator::operator()(const GameEffects::ModifierObjectReference & objA, const GameEffects::Modifiers::TrackedSubject & objB) const {
    /* XP2 assembly
    0x23318d0: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    xp2::unimplemented(0x23318d0);
}

// XP2 pending 0x23318e0
bool DynamicModifierComparator::operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::ModifierObjectReference & objB) const {
    /* XP2 assembly
    0x23318e0: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    xp2::unimplemented(0x23318e0);
}

// XP2 pending 0x23318f0
bool DynamicModifierComparator::operator()(const GameEffects::ModifierObjectReference & objA, xp2::Type<"std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>"> & objB) const {
    /* XP2 assembly
    0x23318f0: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    xp2::unimplemented(0x23318f0);
}

// XP2 pending 0x2331900
bool DynamicModifierComparator::operator()(xp2::Type<"std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>"> & objA, const GameEffects::ModifierObjectReference & objB) const {
    /* XP2 assembly
    0x2331900: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    xp2::unimplemented(0x2331900);
}

// XP2 pending 0x2331910
bool DynamicModifierComparator::operator()(xp2::Type<"std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>"> & objA, xp2::Type<"std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>"> & objB) const {
    /* XP2 assembly
    0x2331910: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    xp2::unimplemented(0x2331910);
}

} // namespace xp2::GameEffects::Modifiers
