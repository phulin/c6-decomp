#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaSimonBolivar
namespace GameEffects::Effects {
class DiplomacyAgendaSimonBolivar : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2438870
    virtual ~DiplomacyAgendaSimonBolivar();  // virtual slot 0
    // XP2 declaration 0x2618a00
    DiplomacyAgendaSimonBolivar();
    // XP2 declaration 0x23d9a00
    static const char * GetTypeName();
    // XP2 declaration 0x23d9a10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d9ba0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23d9da0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x23d9db0
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x23d9dc0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2438890
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23d9a20
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    uint m_MinPromotedUnits;  // offset 0x78
    GameCore::FixedPoint m_PercentageDiffPerStep;  // offset 0x7c
    uint m_NumSteps;  // offset 0x80
    int m_ScorePerStep;  // offset 0x84
};
}
#endif // XP2 scaffold
