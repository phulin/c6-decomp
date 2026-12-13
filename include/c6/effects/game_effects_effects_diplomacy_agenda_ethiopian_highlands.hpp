#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaEthiopianHighlands
namespace GameEffects::Effects {
class DiplomacyAgendaEthiopianHighlands : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433c40
    virtual ~DiplomacyAgendaEthiopianHighlands();  // virtual slot 0
    // XP2 declaration 0x24d3f40
    DiplomacyAgendaEthiopianHighlands();
    // XP2 declaration 0x235f910
    static const char * GetTypeName();
    // XP2 declaration 0x235f920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235fd50
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x235fd90
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x235fdb0
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x235fdc0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x235faf0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x235f930
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    // XP2 declaration 0x235fb40
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
    int m_nearHillsPenalty;  // offset 0x78
    int m_offHillsBonus;  // offset 0x7c
    int m_iMaxDiploMagnitude;  // offset 0x80
    int m_iHighScoreThreshold;  // offset 0x84
    int m_iLowScoreThreshold;  // offset 0x88
};
}
#endif // XP2 scaffold
