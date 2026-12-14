#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityAppeal : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23462c0
    static const char * GetTypeName();
    // XP2 declaration 0x23462d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24311f0
    virtual ~AdjustCityAppeal();
    // XP2 declaration 0x2471ca0
    AdjustCityAppeal();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
