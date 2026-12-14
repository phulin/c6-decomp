#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasAtLeastNumCities : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bc000
    static const char * GetTypeName();
    // XP2 declaration 0x23bc010
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bc2e0
    // XP2 declaration 0x23bc3b0
    virtual ~PlayerHasAtLeastNumCities();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityOccupiedHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnLastCityOccupiedHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuiltHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyedHandle;  // 0xb8
    int m_iNumCities;  // 0xc8
};

} // namespace xp2::GameEffects::Requirements
