#include "GameCore/Congress/ResolutionUnitPromotionTarget.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c598c0
const char * ResolutionUnitPromotionTarget::GetResolutionTypeString() const { return "UnitPromotionClass"; }

} // namespace GameCore::Congress
