#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaShortLifeGlory
namespace GameEffects::Effects {
class DiplomacyAgendaShortLifeGlory : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2436ad0
    virtual ~DiplomacyAgendaShortLifeGlory();  // virtual slot 0
    // XP2 declaration 0x259c690
    DiplomacyAgendaShortLifeGlory();
    // XP2 declaration 0x23ac340
    static const char * GetTypeName();
    // XP2 declaration 0x23ac350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ac550
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23ac620
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x23ac630
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x23ac640
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x23ac360
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23ac390
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    int m_iMajorWarBonus;  // offset 0x78
    int m_iEachWarDeclaredBonus;  // offset 0x7c
    int m_iMaxWarDeclaredBonus;  // offset 0x80
    int m_iNotAtWarPenalty;  // offset 0x84
    int m_iSinceWarPenaltyTurns;  // offset 0x88
};
}
#endif // XP2 scaffold
