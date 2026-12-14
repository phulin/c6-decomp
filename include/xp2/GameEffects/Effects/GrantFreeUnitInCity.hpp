#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantFreeUnitInCity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x236b380
    static const char * GetTypeName();
    // XP2 declaration 0x236b390
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24345c0
    virtual ~GrantFreeUnitInCity();
    // XP2 declaration 0x24e81b0
    GrantFreeUnitInCity();
private:
    GameCore::UnitTypes m_UnitType;  // 0x8
    int m_Amount;  // 0xc
    bool m_AllowUniqueOverride;  // 0x10
};

} // namespace xp2::GameEffects::Effects
