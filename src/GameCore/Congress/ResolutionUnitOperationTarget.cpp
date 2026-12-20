#include "GameCore/Congress/ResolutionUnitOperationTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5f210
Serialization::OStream & ResolutionUnitOperationTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c5f270
Serialization::IStream & ResolutionUnitOperationTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c5ec00
const char* ResolutionUnitOperationTarget::GetResolutionTypeString() const { return "OperationType"; }

} // namespace GameCore::Congress
