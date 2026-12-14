#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantYieldPerExcessLuxuries : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x236ef10
    static const char * GetTypeName();
    // XP2 declaration 0x236ef20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434a70
    virtual ~GrantYieldPerExcessLuxuries();
    // XP2 declaration 0x24f3060
    GrantYieldPerExcessLuxuries();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
