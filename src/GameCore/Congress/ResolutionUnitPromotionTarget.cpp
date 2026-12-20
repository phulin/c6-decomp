#include "GameCore/Congress/ResolutionUnitPromotionTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c59ed0
Serialization::OStream & ResolutionUnitPromotionTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c59f30
Serialization::IStream & ResolutionUnitPromotionTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c598c0
const char* ResolutionUnitPromotionTarget::GetResolutionTypeString() const { return "UnitPromotionClass"; }

} // namespace GameCore::Congress
