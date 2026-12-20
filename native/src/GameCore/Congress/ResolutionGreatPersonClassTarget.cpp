#include "GameCore/Congress/ResolutionGreatPersonClassTarget.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5c260
const char * ResolutionGreatPersonClassTarget::GetResolutionTypeString() const { return "GreatPersonClassType"; }

} // namespace GameCore::Congress
