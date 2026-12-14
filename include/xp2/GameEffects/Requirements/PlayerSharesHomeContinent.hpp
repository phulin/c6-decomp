#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerSharesHomeContinent : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c2ed0
    static const char * GetTypeName();
    // XP2 declaration 0x23c2ee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c3130
    // XP2 declaration 0x23c3200
    virtual ~PlayerSharesHomeContinent();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuiltHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConqueredHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnLastCityConqueredHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyedHandle;  // 0xb8
};

} // namespace xp2::GameEffects::Requirements
