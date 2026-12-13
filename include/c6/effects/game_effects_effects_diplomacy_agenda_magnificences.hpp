#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaMagnificences
namespace GameEffects::Effects {
class DiplomacyAgendaMagnificences : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433e70
    virtual ~DiplomacyAgendaMagnificences();  // virtual slot 0
    // XP2 declaration 0x24d8ad0
    DiplomacyAgendaMagnificences();
    // XP2 declaration 0x2363660
    static const char * GetTypeName();
    // XP2 declaration 0x2363670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2363780
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x2363930
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x2363940
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x2363950
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2363680
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23636b0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    int m_maxNetValue;  // offset 0x78
    int m_adjustPerResource;  // offset 0x7c
};
}
#endif // XP2 scaffold
