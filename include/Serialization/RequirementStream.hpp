#pragma once

namespace GameEffects { class RequirementSystem; }

namespace Serialization {
class IStream;
class OStream;

OStream& operator<<(OStream&, const GameEffects::RequirementSystem&);
IStream& operator>>(IStream&, GameEffects::RequirementSystem&);

} // namespace Serialization
