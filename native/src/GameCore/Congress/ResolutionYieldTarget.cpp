#include "GameCore/Congress/ResolutionYieldTarget.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5d730
const char * ResolutionYieldTarget::GetResolutionTypeString() const { return "YieldType"; }

} // namespace GameCore::Congress
