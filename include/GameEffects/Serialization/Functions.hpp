#pragma once

#include "XP2/Types.hpp"

namespace GameEffects::Serialization {

struct CityObject_t {};
struct GovernorObject_t {};

// XP2 declaration 0x23e9760
bool Load(::Serialization::IStream& loadFrom, ModifierObjectReference& object, CityObject_t);
// XP2 declaration 0x23e98d0
bool Save(::Serialization::OStream& saveTo, const ModifierObjectReference& object, CityObject_t);
// XP2 declaration 0x23ec660
bool Load(::Serialization::IStream& loadFrom, ModifierObjectReference& object, GovernorObject_t);
// XP2 declaration 0x23ec7a0
bool Save(::Serialization::OStream& saveTo, const ModifierObjectReference& object, GovernorObject_t);
} // namespace GameEffects::Serialization
