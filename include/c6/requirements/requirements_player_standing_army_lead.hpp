#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerStandingArmyLead : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2536fb0
    PlayerStandingArmyLead() = default;
    // Linux XP2 RVA 0x2388e00
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_STANDING_ARMY_LEAD"; }
private:
    std::int32_t m_MinimumDelta{};
    float m_StrengthRatio{};
    Unsubscribe m_OnUnitCreatedHandle{};
    Unsubscribe m_OnUnitPromotionEarnedHandle{};
    Unsubscribe m_OnUnitDestroyedHandle{};
};

} // namespace c6::requirements
