#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DistrictTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustDistrictProduction final : public GameEffects::Effects::CityEffect {
    GameCore::DistrictTypes m_District;
    int m_ProductionModifier;
public:
    // XP2 declaration 0x234a880
    static const char * GetTypeName();
    // XP2 declaration 0x234a890
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234a8a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234a960
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x234a9c0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
