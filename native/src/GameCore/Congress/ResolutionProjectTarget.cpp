#include "GameCore/Congress/ResolutionProjectTarget.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5b480
const char * ResolutionProjectTarget::GetResolutionTypeString() const { return "ProjectType"; }

} // namespace GameCore::Congress
