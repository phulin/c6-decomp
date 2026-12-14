#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityOccupied : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b3850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b3b60
    // XP2 declaration 0x23b3c50
    virtual ~CityOccupied();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityOccupiedHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnLastCityOccupiedHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuiltHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyedHandle;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_OnCityLoyaltyChangedHandle;  // 0xc8
    bool m_onlyOwnersCity;  // 0xd8
};

} // namespace xp2::GameEffects::Requirements
