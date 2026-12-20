#include "GameCore/Congress/ResolutionResourceTarget.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c591f0
const char * ResolutionResourceTarget::GetResolutionTypeString() const { return "ResourceType"; }

} // namespace GameCore::Congress
