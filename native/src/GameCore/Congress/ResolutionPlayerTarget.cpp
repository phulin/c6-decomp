#include "GameCore/Congress/ResolutionPlayerTarget.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c58480
const char * ResolutionPlayerTarget::GetResolutionTypeString() const { return "PlayerType"; }

} // namespace GameCore::Congress
