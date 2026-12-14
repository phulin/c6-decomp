#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerMountainCities : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c0e60
    static const char * GetTypeName();
    // XP2 declaration 0x23c0e70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c1220
    // XP2 declaration 0x23c12f0
    virtual ~PlayerMountainCities();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuiltHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConqueredHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnLastCityConqueredHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyedHandle;  // 0xb8
    int m_iMinimumCities;  // 0xc8
    int m_iPercentage;  // 0xcc
    bool m_bBelowPercentage;  // 0xd0
    int m_iDistanceToMountain;  // 0xd4
};

} // namespace xp2::GameEffects::Requirements
