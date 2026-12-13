#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaEndToSuffering
namespace GameEffects::Effects {
class DiplomacyAgendaEndToSuffering : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433d40
    virtual ~DiplomacyAgendaEndToSuffering();  // virtual slot 0
    // XP2 declaration 0x24d6230
    DiplomacyAgendaEndToSuffering();
    // XP2 declaration 0x23615e0
    static const char * GetTypeName();
    // XP2 declaration 0x23615f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2361840
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x2361a90
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x2361aa0
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x2361ab0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2433d60
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x2361600
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    float m_fTargetHolySitePercentage;  // offset 0x78
    float m_fDisappointingHolySitePercentage;  // offset 0x7c
    float m_fTargetLargeCityPercentage;  // offset 0x80
    float m_fDisappointingLargeCityPercentage;  // offset 0x84
    int m_iMaxPositiveModifier;  // offset 0x88
    int m_iMaxNegativeModifier;  // offset 0x8c
};
}
#endif // XP2 scaffold
