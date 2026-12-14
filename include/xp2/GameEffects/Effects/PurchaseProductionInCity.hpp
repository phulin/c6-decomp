#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class PurchaseProductionInCity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2370f10
    static const char * GetTypeName();
    // XP2 declaration 0x2370f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434d30
    virtual ~PurchaseProductionInCity();
    // XP2 declaration 0x24f9c10
    PurchaseProductionInCity();
};

} // namespace xp2::GameEffects::Effects
