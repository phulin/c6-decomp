#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GovernorEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPreventStructuralDamage : public GameEffects::Effects::GovernorEffect {
public:
    // XP2 declaration 0x23d61d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d61e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24381e0
    virtual ~AdjustPreventStructuralDamage();
    // XP2 declaration 0x2609760
    AdjustPreventStructuralDamage();
private:
    bool m_bPreventStructuralDamage;  // 0x8
};

} // namespace xp2::GameEffects::Effects
