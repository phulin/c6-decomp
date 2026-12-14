#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x2388e10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2388e20
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23890e0
    // XP2 declaration 0x2389190
    void Destruct();
    // XP2 declaration 0x23891b0
    GameEffects::RequirementState Test();
    // XP2 declaration 0x2389290
    void OnUnitChanged();
};

} // namespace c6::requirements
