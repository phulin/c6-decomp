#include "GameCore/Congress/ResolutionFeatureTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5eb20
Serialization::OStream & ResolutionFeatureTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c5eb80
Serialization::IStream & ResolutionFeatureTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c5e510
const char* ResolutionFeatureTarget::GetResolutionTypeString() const { return "FeatureType"; }

} // namespace GameCore::Congress
