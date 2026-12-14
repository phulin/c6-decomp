#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustWonderEraProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x235c700
    static const char * GetTypeName();
    // XP2 declaration 0x235c710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24338c0
    virtual ~AdjustWonderEraProduction();
    // XP2 declaration 0x24cd660
    AdjustWonderEraProduction();
private:
    int m_iAmount;  // 0x8
    bool m_bIsWonder;  // 0xc
    int m_StartEra;  // 0x10
    int m_EndEra;  // 0x14
};

} // namespace xp2::GameEffects::Effects
