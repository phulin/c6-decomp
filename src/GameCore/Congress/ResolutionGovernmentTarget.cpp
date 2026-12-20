#include "GameCore/Congress/ResolutionGovernmentTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5b3a0
Serialization::OStream & ResolutionGovernmentTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c5b400
Serialization::IStream & ResolutionGovernmentTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c5ad90
const char* ResolutionGovernmentTarget::GetResolutionTypeString() const { return "GovernmentType"; }

} // namespace GameCore::Congress
