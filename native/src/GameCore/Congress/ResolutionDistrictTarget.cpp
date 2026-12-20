#include "GameCore/Congress/ResolutionDistrictTarget.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c59fb0
const char * ResolutionDistrictTarget::GetResolutionTypeString() const { return "DistrictType"; }

} // namespace GameCore::Congress
