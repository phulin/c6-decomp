#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantCityLoyalty : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23ae0e0
    static const char * GetTypeName();
    // XP2 declaration 0x23ae0f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436d30
    virtual ~GrantCityLoyalty();
    // XP2 declaration 0x25a0f40
    GrantCityLoyalty();
private:
    GameEffects::ArgumentNumeric m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
