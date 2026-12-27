#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityPreventBypassOuterDefenses final : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cf200
    static const char * GetTypeName();
    // XP2 declaration 0x23cf210
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cf220
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cf230
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23cf240
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
