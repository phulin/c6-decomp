#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustSpaceRaceProjectsProduction final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2354080
    static const char * GetTypeName();
    // XP2 declaration 0x2354090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23540a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2354120
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23541b0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
