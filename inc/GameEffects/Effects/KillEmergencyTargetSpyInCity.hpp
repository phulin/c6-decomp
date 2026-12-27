#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"

namespace GameEffects::Effects {

class KillEmergencyTargetSpyInCity final : public GameEffects::Effects::CityEffect {
    GameEffects::ModifierObjectReference m_Owner;
public:
    // XP2 declaration 0x23aea40
    static const char * GetTypeName();
    // XP2 declaration 0x23aea50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23aea60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23aeac0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23aec60
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x23aec70
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
