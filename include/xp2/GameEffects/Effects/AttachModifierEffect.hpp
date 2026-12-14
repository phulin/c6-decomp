#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AttachModifierEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x235e380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433af0
    // XP2 declaration 0x2433b20
    virtual ~AttachModifierEffect();
    // XP2 declaration 0x24d0d00
    AttachModifierEffect();
private:
    GameEffects::Instance * m_pGameEffects;  // 0x8
    GameEffects::ModifierId m_ModifierId;  // 0x10
    GameEffects::ArgumentList m_Arguments;  // 0x28
};

} // namespace xp2::GameEffects::Effects
