#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerStandingArmyLead : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2388e10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2388e20
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x23890e0
    // XP2 declaration 0x2389190
    virtual ~PlayerStandingArmyLead();
private:
    // XP2 declaration 0x23891b0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2389290
    void OnUnitChanged();
    int m_MinimumDelta;  // 0x88
    float m_StrengthRatio;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitCreatedHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitPromotionEarnedHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitDestroyedHandle;  // 0xb0
};

} // namespace xp2::GameEffects::Requirements
