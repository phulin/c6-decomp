#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsNeighbor : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2386520
    static const char * GetTypeName();
    // XP2 declaration 0x2386530
    // XP2 declaration 0x23865b0
    virtual ~PlayerIsNeighbor();
    // XP2 declaration 0x23865d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuiltHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyedHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
