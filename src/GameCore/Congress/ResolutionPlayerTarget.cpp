#include "GameCore/Congress/ResolutionPlayerTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c58a60
Serialization::OStream & ResolutionPlayerTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c58ac0
Serialization::IStream & ResolutionPlayerTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c58480
const char* ResolutionPlayerTarget::GetResolutionTypeString() const { return "PlayerType"; }

} // namespace GameCore::Congress
