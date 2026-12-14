#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class TeamHasMostPromotionClass : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2552710
    TeamHasMostPromotionClass() = default;
    // Linux XP2 RVA 0x2393b70
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_PROMOTION_CLASS"; }
private:
    std::string m_promotionClass{};
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
    Unsubscribe m_OnUnitCreatedEventHandle{};
    Unsubscribe m_OnUnitDestroyedEventHandle{};
    std::int32_t m_team{};
};

} // namespace c6::requirements
