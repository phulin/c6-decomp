#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustAnyoneTradeToFavor : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23cdbf0
    static const char * GetTypeName();
    // XP2 declaration 0x23cdc00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cdc10
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cdca0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23cdcc0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2437470
    virtual ~AdjustAnyoneTradeToFavor();
    // XP2 declaration 0x25e5ef0
    static void Construct();
private:
    int m_iAmount;  // 0x8
};

} // namespace GameEffects::Effects
