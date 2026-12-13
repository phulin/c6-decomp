#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaOpportunist
namespace GameEffects::Effects {
class DiplomacyAgendaOpportunist : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433ed0
    virtual ~DiplomacyAgendaOpportunist();  // virtual slot 0
    // XP2 declaration 0x24d90a0
    DiplomacyAgendaOpportunist();
    // XP2 declaration 0x23639a0
    static const char * GetTypeName();
    // XP2 declaration 0x23639b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2363c10
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x2363cc0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x2363cd0
    virtual bool SupportsRemove() const;  // virtual slot 7
protected:
    // XP2 declaration 0x2363a70
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x2363aa0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    int m_iRecentSurpriseWarBonus;  // offset 0x78
    int m_iSurpriseWarDegradeTurns;  // offset 0x7c
    int m_iEachSurpriseWarBonus;  // offset 0x80
    int m_iNeverSurpriseWarPenalty;  // offset 0x84
};
}
#endif // XP2 scaffold
