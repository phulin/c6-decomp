#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GovernorPromotionModifier : public IProperties {
public:
    std::string m_ModifierId{};
    const GovernorPromotion* m_GovernorPromotionReference{};

    // Linux XP2 RVA 0x242fa80
    [[nodiscard]] const GovernorPromotion* GetGovernorPromotionReference() const { return m_GovernorPromotionReference; }
    // Linux XP2 RVA 0x242fa90
    [[nodiscard]] const char* GetModifierId() const { return m_ModifierId.c_str(); }

};
}
