#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerHasMostPromotionClass : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2526dc0
    PlayerHasMostPromotionClass() = default;
    // Linux XP2 RVA 0x23837d0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MOST_PROMOTION_CLASS"; }
private:
    std::string m_promotionClass{};
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
    Unsubscribe m_OnUnitCreatedEventHandle{};
    Unsubscribe m_OnUnitDestroyedEventHandle{};
};

} // namespace c6::requirements
