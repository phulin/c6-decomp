#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitStrengthFromCulturalIdentity : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23a98f0
    static const char * GetTypeName();
    // XP2 declaration 0x23a9900
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a9910
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a9a60
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23a9b80
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23a9ca0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2436610
    // XP2 declaration 0x2436640
    virtual ~AdjustUnitStrengthFromCulturalIdentity();
    // XP2 declaration 0x25968e0
    AdjustUnitStrengthFromCulturalIdentity();
private:
    GameEffects::Instance * m_pGameEffects;  // 0x8
    GameEffects::ModifierId m_ModifierId;  // 0x10
    GameEffects::ModifierObjectReference m_Owner;  // 0x28
    int m_iMaxAmount;  // 0x38
    int m_iThresholdPercent;  // 0x3c
    int m_iCalculatedAmount;  // 0x40
};

} // namespace xp2::GameEffects::Effects
