#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GovernorPromotionCondition : public IProperties {
public:
    const Era* m_EarliestGameEraReference{};

    // Linux XP2 RVA 0x2b0d950
    [[nodiscard]] const Era* GetEarliestGameEraReference() const { return m_EarliestGameEraReference; }

    std::uint32_t m_GovernorPromotionTypeHash{};

    // Linux XP2 RVA 0x2b0d940
    [[nodiscard]] std::uint32_t GetGovernorPromotionTypeHash() const { return m_GovernorPromotionTypeHash; }

};
}
