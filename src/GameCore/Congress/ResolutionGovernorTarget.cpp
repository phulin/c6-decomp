#include "GameCore/Congress/ResolutionGovernorTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5d650
Serialization::OStream & ResolutionGovernorTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c5d6b0
Serialization::IStream & ResolutionGovernorTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c5d040
const char* ResolutionGovernorTarget::GetResolutionTypeString() const { return "GovernorType"; }

} // namespace GameCore::Congress
