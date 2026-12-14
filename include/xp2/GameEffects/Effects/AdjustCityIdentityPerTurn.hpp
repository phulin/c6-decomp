#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityIdentityPerTurn : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a3120
    static const char * GetTypeName();
    // XP2 declaration 0x23a3130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435b10
    virtual ~AdjustCityIdentityPerTurn();
    // XP2 declaration 0x257ad50
    AdjustCityIdentityPerTurn();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
