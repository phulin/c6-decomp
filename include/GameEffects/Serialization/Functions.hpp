#pragma once

#include "XP2/Types.hpp"

namespace GameEffects::Serialization {

struct CityObject_t {};
struct GovernorObject_t {};

bool Load(::Serialization::IStream& loadFrom, ModifierObjectReference& object, CityObject_t);
bool Save(::Serialization::OStream& saveTo, const ModifierObjectReference& object, CityObject_t);
bool Load(::Serialization::IStream& loadFrom, ModifierObjectReference& object, GovernorObject_t);
bool Save(::Serialization::OStream& saveTo, const ModifierObjectReference& object, GovernorObject_t);
} // namespace GameEffects::Serialization
