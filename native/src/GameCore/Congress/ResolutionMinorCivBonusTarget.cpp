#include "GameCore/Congress/ResolutionMinorCivBonusTarget.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5c950
const char * ResolutionMinorCivBonusTarget::GetResolutionTypeString() const { return "MinorCivBonusType"; }

} // namespace GameCore::Congress
