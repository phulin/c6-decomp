#pragma once

#include "c6/requirements.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerStandingArmyLead
namespace GameEffects::Requirements {
class PlayerStandingArmyLead : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23890e0
    // XP2 declaration 0x2389190
    virtual ~PlayerStandingArmyLead();  // virtual slot 0
    // XP2 declaration 0x2388e10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2388e20
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x23891b0
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2389290
    void OnUnitChanged();
    int m_MinimumDelta;  // offset 0x88
    float m_StrengthRatio;  // offset 0x8c
    GameCore::Message::Handle m_OnUnitCreatedHandle;  // offset 0x90
    GameCore::Message::Handle m_OnUnitPromotionEarnedHandle;  // offset 0xa0
    GameCore::Message::Handle m_OnUnitDestroyedHandle;  // offset 0xb0
};
}
#endif // XP2 scaffold
