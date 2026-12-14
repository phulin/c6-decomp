#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustNeutralizeIndefinitely : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a5600
    static const char * GetTypeName();
    // XP2 declaration 0x23a5610
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a5620
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a5680
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a56d0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2435ef0
    virtual ~AdjustNeutralizeIndefinitely();
    // XP2 declaration 0x2584530
    AdjustNeutralizeIndefinitely();
private:
    bool m_bNeutralizedIndefinitely;  // 0x8
};

} // namespace xp2::GameEffects::Effects
