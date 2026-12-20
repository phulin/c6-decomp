#include "GameCore/Congress/ResolutionReligionTarget.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c58b20
const char * ResolutionReligionTarget::GetResolutionTypeString() const { return "ReligionType"; }

} // namespace GameCore::Congress
