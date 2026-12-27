#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityIgnoreStrategicResourceRequirements final : public GameEffects::Effects::CityEffect {
    bool m_Ignore;
public:
    // XP2 declaration 0x23a3490
    static const char * GetTypeName();
    // XP2 declaration 0x23a34a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a34b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a3510
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a3530
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
