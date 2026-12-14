#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantYieldPerGreatWorkInCity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x236f2e0
    static const char * GetTypeName();
    // XP2 declaration 0x236f2f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434ab0
    virtual ~GrantYieldPerGreatWorkInCity();
    // XP2 declaration 0x24f3b20
    GrantYieldPerGreatWorkInCity();
private:
    GameCore::GreatWorkObjectTypes m_GreatWorkObjectType;  // 0x8
    GameCore::YieldTypes m_Yield;  // 0xc
    int m_Amount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
