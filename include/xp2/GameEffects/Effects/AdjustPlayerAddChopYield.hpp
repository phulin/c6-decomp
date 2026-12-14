#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerAddChopYield : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d2440
    static const char * GetTypeName();
    // XP2 declaration 0x23d2450
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437c00
    virtual ~AdjustPlayerAddChopYield();
    // XP2 declaration 0x25f9ed0
    AdjustPlayerAddChopYield();
private:
    int m_iAmount;  // 0x8
    GameCore::YieldTypes m_eYield;  // 0xc
    GameCore::FeatureTypes m_eFeature;  // 0x10
};

} // namespace xp2::GameEffects::Effects
