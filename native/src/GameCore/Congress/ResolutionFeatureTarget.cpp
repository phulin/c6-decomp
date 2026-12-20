#include "GameCore/Congress/ResolutionFeatureTarget.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5e510
const char * ResolutionFeatureTarget::GetResolutionTypeString() const { return "FeatureType"; }

} // namespace GameCore::Congress
