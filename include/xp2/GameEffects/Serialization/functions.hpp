#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects::Serialization {

// XP2 declaration 0x23e9760
bool Load(xp2::Serialization::IStream & loadFrom, GameEffects::ModifierObjectReference & object, xp2::Type<"GameEffects::Serialization::CityObject_t">);
// XP2 declaration 0x23e98d0
bool Save(xp2::Serialization::OStream & saveTo, const GameEffects::ModifierObjectReference & object, xp2::Type<"GameEffects::Serialization::CityObject_t">);
// XP2 declaration 0x23ec660
bool Load(xp2::Serialization::IStream & loadFrom, GameEffects::ModifierObjectReference & object, xp2::Type<"GameEffects::Serialization::GovernorObject_t">);
// XP2 declaration 0x23ec7a0
bool Save(xp2::Serialization::OStream & saveTo, const GameEffects::ModifierObjectReference & object, xp2::Type<"GameEffects::Serialization::GovernorObject_t">);
} // namespace xp2::GameEffects::Serialization
