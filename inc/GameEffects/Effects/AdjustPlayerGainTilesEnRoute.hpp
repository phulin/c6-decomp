#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerGainTilesEnRoute final : public GameEffects::Effects::PlayerEffect {
    int i_GainTileRadius;
public:
    // XP2 declaration 0x23a75e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a75f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a7600
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a7680
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a76a0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
