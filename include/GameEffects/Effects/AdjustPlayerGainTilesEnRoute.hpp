#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustPlayerGainTilesEnRoute : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a7600
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a7680
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a76a0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2436270
    virtual ~AdjustPlayerGainTilesEnRoute();
    // XP2 declaration 0x258dbb0
    static void Construct();
private:
    int i_GainTileRadius;  // 0x8
};

} // namespace GameEffects::Effects
