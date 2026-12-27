#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/EraTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityTourismLateEras final : public GameEffects::Effects::CityEffect {
    GameCore::EraTypes m_eMinEra;
    int m_iModifier;
public:
    // XP2 declaration 0x2347f10
    static const char * GetTypeName();
    // XP2 declaration 0x2347f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2347f30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2347ff0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2348010
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
