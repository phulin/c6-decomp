#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/Effects/TooltippedTrackedValue.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerDiplomaticVP final : public GameEffects::Effects::PlayerEffect, private GameEffects::Effects::TooltippedTrackedValue {
    bool m_bVictoryResolution;
public:
    // XP2 declaration 0x23d32d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d32e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d3390
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d32f0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d3380
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
