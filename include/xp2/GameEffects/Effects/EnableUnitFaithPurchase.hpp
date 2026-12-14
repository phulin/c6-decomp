#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class EnableUnitFaithPurchase : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23696b0
    static const char * GetTypeName();
    // XP2 declaration 0x23696c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24342b0
    // XP2 declaration 0x24342e0
    virtual ~EnableUnitFaithPurchase();
    // XP2 declaration 0x24e0ef0
    EnableUnitFaithPurchase();
private:
    xp2::Type<"std::__1::string"> m_szTag;  // 0x8
};

} // namespace xp2::GameEffects::Effects
