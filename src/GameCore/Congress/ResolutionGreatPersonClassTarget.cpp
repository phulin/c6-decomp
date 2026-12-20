#include "GameCore/Congress/ResolutionGreatPersonClassTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5c870
Serialization::OStream & ResolutionGreatPersonClassTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c5c8d0
Serialization::IStream & ResolutionGreatPersonClassTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c5c260
const char* ResolutionGreatPersonClassTarget::GetResolutionTypeString() const { return "GreatPersonClassType"; }

} // namespace GameCore::Congress
