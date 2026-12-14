#pragma once

#include "xp2/types.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class AttachModifierToAdjacentPlotUnits : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23aad10
    static const char * GetTypeName();
    // XP2 declaration 0x23aad20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23aad70
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23aaf50
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23ab220
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23ab230
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2436980
    // XP2 declaration 0x24369b0
    virtual ~AttachModifierToAdjacentPlotUnits();
    // XP2 declaration 0x259a9d0
    AttachModifierToAdjacentPlotUnits();
private:
    GameEffects::Instance * m_pGameEffects;  // 0x8
    GameEffects::ModifierId m_ModifierId;  // 0x10
    GameEffects::ArgumentList m_Arguments;  // 0x28
};

} // namespace GameEffects::Effects
