#include "GameCore/Congress/ResolutionProjectTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5ba90
Serialization::OStream & ResolutionProjectTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c5baf0
Serialization::IStream & ResolutionProjectTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c5b480
const char* ResolutionProjectTarget::GetResolutionTypeString() const { return "ProjectType"; }

} // namespace GameCore::Congress
