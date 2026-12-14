#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasGreatPerson : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bd7b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bd7c0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x23bda60
    // XP2 declaration 0x23bdb30
    virtual ~PlayerHasGreatPerson();
private:
    // XP2 declaration 0x23bdb50
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bdcc0
    void OnUnitChanged(GameCore::Unit::Instance * pkUnit);
    xp2::Type<"GameCore::Message::Handle"> m_OnGreatPersonCreated;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnGreatPersonActivated;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitRetreated;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitDestroyed;  // 0xb8
    GameCore::GreatPersonIndividualTypes m_eGreatPerson;  // 0xc8
};

} // namespace xp2::GameEffects::Requirements
