#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitPromotionPrereq : public IProperties {
public:
    const UnitPromotion* m_PrereqUnitPromotionReference{};

    // Linux XP2 RVA 0x2c190e0
    [[nodiscard]] const UnitPromotion* GetPrereqUnitPromotionReference() const { return m_PrereqUnitPromotionReference; }

};
}
