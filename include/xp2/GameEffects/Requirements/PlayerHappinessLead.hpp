#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHappinessLead : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bb420
    static const char * GetTypeName();
    // XP2 declaration 0x23bb430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bb7f0
    // XP2 declaration 0x23bb8e0
    virtual ~PlayerHappinessLead();
private:
    int m_MinimumDelta;  // 0x88
    float m_HappinessRatio;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingConstructedHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingDestroyedHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingPillagedHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictConstructedHandle;  // 0xc0
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictDestroyedHandle;  // 0xd0
};

} // namespace xp2::GameEffects::Requirements
