#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerOnNonHomeContinent : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c1e70
    static const char * GetTypeName();
    // XP2 declaration 0x23c1e80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c20d0
    // XP2 declaration 0x23c21a0
    virtual ~PlayerOnNonHomeContinent();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuiltHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConqueredHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnLastCityConqueredHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyedHandle;  // 0xb8
};

} // namespace xp2::GameEffects::Requirements
