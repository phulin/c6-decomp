#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAllGreatWorksYieldsModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23cd3b0
    static const char * GetTypeName();
    // XP2 declaration 0x23cd3c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24373c0
    virtual ~AdjustAllGreatWorksYieldsModifier();
    // XP2 declaration 0x25e4940
    AdjustAllGreatWorksYieldsModifier();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
