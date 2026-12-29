#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects::Serialization { struct CityObject_t; }
namespace GameEffects::Serialization { struct GovernorObject_t; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Serialization {

// XP2 declaration 0x23e9760
bool Load(::Serialization::IStream & loadFrom, GameEffects::ModifierObjectReference & object, GameEffects::Serialization::CityObject_t);
// XP2 declaration 0x23ec660
bool Load(::Serialization::IStream & loadFrom, GameEffects::ModifierObjectReference & object, GameEffects::Serialization::GovernorObject_t);
// XP2 declaration 0x23e98d0
bool Save(::Serialization::OStream & saveTo, const GameEffects::ModifierObjectReference & object, GameEffects::Serialization::CityObject_t);
// XP2 declaration 0x23ec7a0
bool Save(::Serialization::OStream & saveTo, const GameEffects::ModifierObjectReference & object, GameEffects::Serialization::GovernorObject_t);

} // namespace GameEffects::Serialization
