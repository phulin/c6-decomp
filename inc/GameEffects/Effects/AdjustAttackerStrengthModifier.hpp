#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/BaseEffect.hpp"
#include "GameEffects/Identifier.hpp"
#include "GameEffects/ModifierId.hpp"
#include "GameEffects/ModifierObjectReference.hpp"

namespace GameEffects::Effects {

class AdjustAttackerStrengthModifier final : public GameEffects::Effects::BaseEffect {
    GameEffects::Instance * m_pGameEffects;
    GameEffects::ModifierId m_ModifierId;
    int m_Amount;
    int m_StackPercent;
public:
    // XP2 declaration 0x25751a0
    AdjustAttackerStrengthModifier() = default;
    AdjustAttackerStrengthModifier(const GameEffects::Effects::AdjustAttackerStrengthModifier &);
    AdjustAttackerStrengthModifier(GameEffects::Effects::AdjustAttackerStrengthModifier &&);
    GameEffects::Effects::AdjustAttackerStrengthModifier & operator=(const GameEffects::Effects::AdjustAttackerStrengthModifier &);
    GameEffects::Effects::AdjustAttackerStrengthModifier & operator=(GameEffects::Effects::AdjustAttackerStrengthModifier &&);
    // XP2 declaration 0x24358c0
    // XP2 declaration 0x24358f0
    virtual ~AdjustAttackerStrengthModifier() = default;
    // XP2 declaration 0x23a1c40
    static const char * GetTypeName();
    // XP2 declaration 0x23a1c50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a1c60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a1d60
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23a1e20
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects
