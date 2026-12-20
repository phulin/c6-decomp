#include "GameCore/Congress/ResolutionMinorCivBonusTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5cf60
Serialization::OStream & ResolutionMinorCivBonusTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c5cfc0
Serialization::IStream & ResolutionMinorCivBonusTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c5c950
const char* ResolutionMinorCivBonusTarget::GetResolutionTypeString() const { return "MinorCivBonusType"; }

} // namespace GameCore::Congress
