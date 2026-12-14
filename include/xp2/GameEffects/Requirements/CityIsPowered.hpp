#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityIsPowered : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23f2100
    static const char * GetTypeName();
    // XP2 declaration 0x23f2110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f21d0
    // XP2 declaration 0x23f2230
    virtual ~CityIsPowered();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityPowerChanged;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
