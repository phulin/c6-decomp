#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustPlayerProperty : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234fa80
    static const char * GetTypeName();
    // XP2 declaration 0x234fa90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234faa0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234fb90
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234fc00
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x24322d0
    virtual ~AdjustPlayerProperty();
    // XP2 declaration 0x249ade0
    static void Construct();
private:
    uint32_t m_Key;  // 0x8
    int32_t m_Amount;  // 0xc
};

} // namespace GameEffects::Effects
