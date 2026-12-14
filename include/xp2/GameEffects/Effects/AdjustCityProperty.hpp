#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityProperty : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23476b0
    static const char * GetTypeName();
    // XP2 declaration 0x23476c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23476d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23477c0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2347830
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x2431420
    virtual ~AdjustCityProperty();
    // XP2 declaration 0x2477300
    AdjustCityProperty();
private:
    uint32_t m_Key;  // 0x8
    int32_t m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
