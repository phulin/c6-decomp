#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class CityRemoveOtherReligions : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x235f2a0
    static const char * GetTypeName();
    // XP2 declaration 0x235f2b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235f2c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235f340
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x235f3b0
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x2433c00
    virtual ~CityRemoveOtherReligions();
    // XP2 declaration 0x24d33a0
    CityRemoveOtherReligions();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
