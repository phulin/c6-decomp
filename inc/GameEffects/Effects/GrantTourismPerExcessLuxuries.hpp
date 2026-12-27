#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class GrantTourismPerExcessLuxuries final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x236d700
    static const char * GetTypeName();
    // XP2 declaration 0x236d710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236d720
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236d7a0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236d8c0
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x236d8d0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
