#pragma once

#include "xp2/types.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class AttachModifierPlotUnitsEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23ab240
    static const char * GetTypeName();
    // XP2 declaration 0x23ab250
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ab2a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ab480
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23ab6d0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23ab6e0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x24369d0
    // XP2 declaration 0x2436a00
    virtual ~AttachModifierPlotUnitsEffect();
    // XP2 declaration 0x259af80
    AttachModifierPlotUnitsEffect();
private:
    GameEffects::Instance * m_pGameEffects;  // 0x8
    GameEffects::ModifierId m_ModifierId;  // 0x10
    GameEffects::ArgumentList m_Arguments;  // 0x28
};

} // namespace GameEffects::Effects
