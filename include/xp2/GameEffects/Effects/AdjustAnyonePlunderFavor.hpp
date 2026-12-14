#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAnyonePlunderFavor : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23cdb00
    static const char * GetTypeName();
    // XP2 declaration 0x23cdb10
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
    AdjustAnyonePlunderFavor();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
