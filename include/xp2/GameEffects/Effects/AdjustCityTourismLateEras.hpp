#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityTourismLateEras : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2347f10
    static const char * GetTypeName();
    // XP2 declaration 0x2347f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431500
    virtual ~AdjustCityTourismLateEras();
    // XP2 declaration 0x2479a10
    AdjustCityTourismLateEras();
private:
    GameCore::EraTypes m_eMinEra;  // 0x8
    int m_iModifier;  // 0xc
};

} // namespace xp2::GameEffects::Effects
