#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433d40
class DiplomacyAgendaEndToSuffering : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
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

} // namespace GameEffects::Effects
