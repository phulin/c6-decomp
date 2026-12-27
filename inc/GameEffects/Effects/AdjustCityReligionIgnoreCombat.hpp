#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityReligionIgnoreCombat final : public GameEffects::Effects::CityEffect {
    bool m_bEnable;
public:
    // XP2 declaration 0x23a3560
    static const char * GetTypeName();
    // XP2 declaration 0x23a3570
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a3580
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a35e0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a3600
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
