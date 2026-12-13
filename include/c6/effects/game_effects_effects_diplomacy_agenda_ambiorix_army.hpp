#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaAmbiorixArmy
namespace GameEffects::Effects {
class DiplomacyAgendaAmbiorixArmy : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433c60
    virtual ~DiplomacyAgendaAmbiorixArmy();  // virtual slot 0
    // XP2 declaration 0x24d4510
    DiplomacyAgendaAmbiorixArmy();
    // XP2 declaration 0x235fe10
    static const char * GetTypeName();
    // XP2 declaration 0x235fe20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235ffb0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x2360050
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x2360060
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x2360070
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x23600c0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x235fe30
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    int m_minUnitsNeeded;  // offset 0x78
    int m_deltaUnits;  // offset 0x7c
    int m_maxSteps;  // offset 0x80
    int m_adjustPerStep;  // offset 0x84
};
}
#endif // XP2 scaffold
