#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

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
    AdjustAnyoneTradeToFavor();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
