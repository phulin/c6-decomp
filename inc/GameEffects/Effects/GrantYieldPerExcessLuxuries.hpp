#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class GrantYieldPerExcessLuxuries final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x236ef10
    static const char * GetTypeName();
    // XP2 declaration 0x236ef20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236ef30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236eff0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236f060
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x236f070
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
