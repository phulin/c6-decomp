#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDisablePatronage : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a4810
    static const char * GetTypeName();
    // XP2 declaration 0x23a4820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a4830
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a48d0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a48f0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a4920
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2435da0
    virtual ~AdjustDisablePatronage();
    // XP2 declaration 0x25813d0
    AdjustDisablePatronage();
private:
    bool m_bDisable;  // 0x8
    GameCore::YieldTypes m_Yield;  // 0xc
};

} // namespace xp2::GameEffects::Effects
