#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaEndToSuffering : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23615e0
    static const char * GetTypeName();
    // XP2 declaration 0x23615f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2361600
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2361840
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2361a90
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2361aa0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2361ab0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433d40
    virtual ~DiplomacyAgendaEndToSuffering();
protected:
    // XP2 declaration 0x2433d60
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x24d6230
    DiplomacyAgendaEndToSuffering();
private:
    float m_fTargetHolySitePercentage;  // 0x78
    float m_fDisappointingHolySitePercentage;  // 0x7c
    float m_fTargetLargeCityPercentage;  // 0x80
    float m_fDisappointingLargeCityPercentage;  // 0x84
    int m_iMaxPositiveModifier;  // 0x88
    int m_iMaxNegativeModifier;  // 0x8c
};

} // namespace xp2::GameEffects::Effects
