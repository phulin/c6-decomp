#pragma once

#include "Serialization/Stream.hpp"
#include "XP2/Types.hpp"

namespace Serialization {

OStream& operator<<(OStream&, const GameEffects::ArgumentDefinition&);
IStream& operator>>(IStream&, GameEffects::ArgumentDefinition&);
OStream& operator<<(OStream&, const GameEffects::ModifierDefinitionReference&);
IStream& operator>>(IStream&, GameEffects::ModifierDefinitionReference&);
OStream& operator<<(OStream&, const GameEffects::ModifierSystem&);
IStream& operator>>(IStream&, GameEffects::ModifierSystem&);

} // namespace Serialization
