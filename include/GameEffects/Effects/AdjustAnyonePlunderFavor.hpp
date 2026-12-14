#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustAnyonePlunderFavor : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cdb20
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cdbb0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23cdbd0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2437450
    virtual ~AdjustAnyonePlunderFavor();
    // XP2 declaration 0x25e5990
    static void Construct();
private:
    int m_iAmount;  // 0x8
};

} // namespace GameEffects::Effects
