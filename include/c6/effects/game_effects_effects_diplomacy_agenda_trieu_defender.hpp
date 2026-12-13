#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaTrieuDefender
namespace GameEffects::Effects {
class DiplomacyAgendaTrieuDefender : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433fb0
    virtual ~DiplomacyAgendaTrieuDefender();  // virtual slot 0
    // XP2 declaration 0x24dada0
    DiplomacyAgendaTrieuDefender();
    // XP2 declaration 0x2364e40
    static const char * GetTypeName();
    // XP2 declaration 0x2364e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2365010
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23650d0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x23650e0
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x23650f0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2364fd0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x2364e60
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    // XP2 declaration 0x2365000
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
    int m_maxBonus;  // offset 0x78
    int m_maxPenalty;  // offset 0x7c
    int m_incrementPeace;  // offset 0x80
    int m_incrementWar;  // offset 0x84
};
}
#endif // XP2 scaffold
