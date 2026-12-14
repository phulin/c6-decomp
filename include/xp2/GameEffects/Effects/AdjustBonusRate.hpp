#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustBonusRate : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a1ee0
    static const char * GetTypeName();
    // XP2 declaration 0x23a1ef0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a1f00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a1ff0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a2000
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2435910
    virtual ~AdjustBonusRate();
    // XP2 declaration 0x2575710
    AdjustBonusRate();
private:
    int m_iBonusRate;  // 0x8
    GameCore::GovernmentBonusTypes m_eBonus;  // 0xc
};

} // namespace xp2::GameEffects::Effects
