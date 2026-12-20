#include "GameCore/Congress/ResolutionGovernmentTarget.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5ad90
const char * ResolutionGovernmentTarget::GetResolutionTypeString() const { return "GovernmentType"; }

} // namespace GameCore::Congress
