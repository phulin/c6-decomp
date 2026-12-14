#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustAccumulatingBonus : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a1510
    static const char * GetTypeName();
    // XP2 declaration 0x23a1520
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a1530
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a1670
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a1680
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x24357f0
    virtual ~AdjustAccumulatingBonus();
    // XP2 declaration 0x25736b0
    static void Construct();
private:
    int m_iIncrement;  // 0x8
    int m_iInterval;  // 0xc
    GameCore::GovernmentBonusTypes m_eBonus;  // 0x10
};

} // namespace GameEffects::Effects
