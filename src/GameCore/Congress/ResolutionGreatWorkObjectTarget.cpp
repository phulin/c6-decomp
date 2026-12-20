#include "GameCore/Congress/ResolutionGreatWorkObjectTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5c180
Serialization::OStream & ResolutionGreatWorkObjectTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c5c1e0
Serialization::IStream & ResolutionGreatWorkObjectTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c5bb70
const char* ResolutionGreatWorkObjectTarget::GetResolutionTypeString() const { return "GreatWorkObjectType"; }

} // namespace GameCore::Congress
