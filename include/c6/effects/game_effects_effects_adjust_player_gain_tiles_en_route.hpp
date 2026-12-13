#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerGainTilesEnRoute
namespace GameEffects::Effects {
class AdjustPlayerGainTilesEnRoute : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2436270
    virtual ~AdjustPlayerGainTilesEnRoute();  // virtual slot 0
    // XP2 declaration 0x258dbb0
    AdjustPlayerGainTilesEnRoute();
    // XP2 declaration 0x23a75e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a75f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a7600
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23a7680
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23a76a0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    int i_GainTileRadius;  // offset 0x8
};
}
#endif // XP2 scaffold
