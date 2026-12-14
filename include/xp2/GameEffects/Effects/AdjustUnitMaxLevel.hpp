#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitMaxLevel : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2359600
    static const char * GetTypeName();
    // XP2 declaration 0x2359610
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2359620
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23596a0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23596c0
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x24332d0
    virtual ~AdjustUnitMaxLevel();
    // XP2 declaration 0x24c0e20
    AdjustUnitMaxLevel();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
