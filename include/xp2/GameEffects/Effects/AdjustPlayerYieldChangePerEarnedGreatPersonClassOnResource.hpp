#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2352640
    static const char * GetTypeName();
    // XP2 declaration 0x2352650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24326e0
    virtual ~AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource();
    // XP2 declaration 0x24a50b0
    AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource();
private:
    GameCore::GreatPersonClassTypes m_GreatPersonClass;  // 0x8
    GameCore::ResourceTypes m_Resource;  // 0xc
    GameCore::YieldTypes m_Yield;  // 0x10
    int m_Amount;  // 0x14
};

} // namespace xp2::GameEffects::Effects
