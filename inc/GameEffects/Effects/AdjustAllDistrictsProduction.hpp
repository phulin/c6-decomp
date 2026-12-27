#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustAllDistrictsProduction final : public GameEffects::Effects::CityEffect {
    int m_Amount;
    bool m_NotSpecialty;
public:
    // XP2 declaration 0x23449f0
    static const char * GetTypeName();
    // XP2 declaration 0x2344a00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2344a10
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2344ac0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2344b60
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
