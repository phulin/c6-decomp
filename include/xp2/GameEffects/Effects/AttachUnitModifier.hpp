#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AttachUnitModifier : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23ab6f0
    static const char * GetTypeName();
    // XP2 declaration 0x23ab700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ab750
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ab8a0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23aba50
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2436a20
    // XP2 declaration 0x2436a50
    virtual ~AttachUnitModifier();
    // XP2 declaration 0x259b510
    AttachUnitModifier();
private:
    GameEffects::Instance * m_pGameEffects;  // 0x8
    GameEffects::ModifierObjectReference m_Owner;  // 0x10
    GameEffects::ModifierId m_ModifierId;  // 0x20
};

} // namespace xp2::GameEffects::Effects
