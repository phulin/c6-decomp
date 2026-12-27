#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityPopulationCreateUnit final : public GameEffects::Effects::CityEffect {
    int m_Amount;
    GameCore::UnitTypes m_UnitType;
public:
    // XP2 declaration 0x23cf0e0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf0f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cf100
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cf1c0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23cf1e0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
