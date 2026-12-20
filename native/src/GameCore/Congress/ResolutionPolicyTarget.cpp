#include "GameCore/Congress/ResolutionPolicyTarget.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5a6a0
const char * ResolutionPolicyTarget::GetResolutionTypeString() const { return "PolicyType"; }

} // namespace GameCore::Congress
