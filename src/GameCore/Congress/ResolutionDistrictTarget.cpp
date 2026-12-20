#include "GameCore/Congress/ResolutionDistrictTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5a5c0
Serialization::OStream & ResolutionDistrictTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c5a620
Serialization::IStream & ResolutionDistrictTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c59fb0
const char* ResolutionDistrictTarget::GetResolutionTypeString() const { return "DistrictType"; }

} // namespace GameCore::Congress
