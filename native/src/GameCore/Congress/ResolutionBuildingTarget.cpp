#include "GameCore/Congress/ResolutionBuildingTarget.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5de20
const char * ResolutionBuildingTarget::GetResolutionTypeString() const { return "BuildingType"; }

} // namespace GameCore::Congress
