#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityReligionIgnorePressure final : public GameEffects::Effects::CityEffect {
    bool m_bEnable;
public:
    // XP2 declaration 0x23a3630
    static const char * GetTypeName();
    // XP2 declaration 0x23a3640
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a3650
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a36b0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a36d0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
