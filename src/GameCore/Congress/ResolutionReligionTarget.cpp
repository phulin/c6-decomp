#include "GameCore/Congress/ResolutionReligionTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c59130
Serialization::OStream & ResolutionReligionTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c59190
Serialization::IStream & ResolutionReligionTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c58b20
const char* ResolutionReligionTarget::GetResolutionTypeString() const { return "ReligionType"; }

} // namespace GameCore::Congress
