#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityAllowedIncomingRegionalStacking final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_eYield;
public:
    // XP2 declaration 0x23a2810
    static const char * GetTypeName();
    // XP2 declaration 0x23a2820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a2830
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a28a0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a28c0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
