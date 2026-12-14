#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitHasAbility : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2396cb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2396cc0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2396e30
    // XP2 declaration 0x2396eb0
    virtual ~UnitHasAbility();
private:
    // XP2 declaration 0x2396ed0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2396f20
    void OnUnitAbilityChanged(GameEffects::UnitReference unit, GameCore::UnitAbilityTypes ability);
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitAbilityEarnedHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitAbilityRevokedHandle;  // 0x98
    GameCore::UnitAbilityTypes m_AbilityType;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
