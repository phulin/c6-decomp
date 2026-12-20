#include "GameCore/Congress/ResolutionResourceTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c59800
Serialization::OStream & ResolutionResourceTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c59860
Serialization::IStream & ResolutionResourceTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c591f0
const char* ResolutionResourceTarget::GetResolutionTypeString() const { return "ResourceType"; }

} // namespace GameCore::Congress
