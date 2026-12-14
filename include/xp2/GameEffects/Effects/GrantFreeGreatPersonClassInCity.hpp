#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantFreeGreatPersonClassInCity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x236ab40
    static const char * GetTypeName();
    // XP2 declaration 0x236ab50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24344d0
    virtual ~GrantFreeGreatPersonClassInCity();
    // XP2 declaration 0x24e6030
    GrantFreeGreatPersonClassInCity();
private:
    GameCore::GreatPersonClassTypes m_GreatPersonClassType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
