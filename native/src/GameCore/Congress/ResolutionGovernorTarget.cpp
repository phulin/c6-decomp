#include "GameCore/Congress/ResolutionGovernorTarget.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5d040
const char * ResolutionGovernorTarget::GetResolutionTypeString() const { return "GovernorType"; }

} // namespace GameCore::Congress
