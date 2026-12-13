#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaKublaiPax
namespace GameEffects::Effects {
class DiplomacyAgendaKublaiPax : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433df0
    virtual ~DiplomacyAgendaKublaiPax();  // virtual slot 0
    // XP2 declaration 0x24d7970
    DiplomacyAgendaKublaiPax();
    // XP2 declaration 0x2362870
    static const char * GetTypeName();
    // XP2 declaration 0x2362880
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2362a90
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x2362d60
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x2362d70
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x2362d80
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2362a50
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x2362890
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    // XP2 declaration 0x2362a80
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
    int m_topMilitaryBonus;  // offset 0x78
    int m_topThirdMilitaryBonus;  // offset 0x7c
    int m_bottomHalfMilitaryPenalty;  // offset 0x80
    int m_gptBonus;  // offset 0x84
    int m_gptPenalty;  // offset 0x88
};
}
#endif // XP2 scaffold
