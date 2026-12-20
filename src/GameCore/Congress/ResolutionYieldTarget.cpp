#include "GameCore/Congress/ResolutionYieldTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5dd40
Serialization::OStream & ResolutionYieldTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c5dda0
Serialization::IStream & ResolutionYieldTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c5d730
const char* ResolutionYieldTarget::GetResolutionTypeString() const { return "YieldType"; }

} // namespace GameCore::Congress
