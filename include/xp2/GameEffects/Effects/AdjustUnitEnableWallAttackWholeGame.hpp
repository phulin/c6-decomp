#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitEnableWallAttackWholeGame : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d7bc0
    static const char * GetTypeName();
    // XP2 declaration 0x23d7bd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d7be0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7c40
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d7c70
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2438530
    virtual ~AdjustUnitEnableWallAttackWholeGame();
    // XP2 declaration 0x2611dc0
    AdjustUnitEnableWallAttackWholeGame();
private:
    bool m_Enable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
