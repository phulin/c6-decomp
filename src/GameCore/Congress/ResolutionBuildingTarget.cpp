#include "GameCore/Congress/ResolutionBuildingTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5e430
Serialization::OStream & ResolutionBuildingTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c5e490
Serialization::IStream & ResolutionBuildingTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c5de20
const char* ResolutionBuildingTarget::GetResolutionTypeString() const { return "BuildingType"; }

} // namespace GameCore::Congress
