#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt
namespace GameEffects::Effects {
class DiplomacyAgendaWithShieldOrOnIt : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433fd0
    virtual ~DiplomacyAgendaWithShieldOrOnIt();  // virtual slot 0
    // XP2 declaration 0x24db370
    DiplomacyAgendaWithShieldOrOnIt();
    // XP2 declaration 0x2365140
    static const char * GetTypeName();
    // XP2 declaration 0x2365150
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2365970
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23659c0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x23659d0
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x23659e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2365480
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x2365160
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    // XP2 declaration 0x23654d0
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
    int m_iWentToWarBonus;  // offset 0x78
    int m_iMinWarLengthTurns;  // offset 0x7c
    int m_iAvoidedWarPenalty;  // offset 0x80
    int m_iturnsToRampAWP;  // offset 0x84
    int m_iPaidForPeacePenalty;  // offset 0x88
    int m_iturnsToFadeP4P;  // offset 0x8c
    int m_iMaxDiploMagnitude;  // offset 0x90
    int m_iHighScoreThreshold;  // offset 0x94
    int m_iLowScoreThreshold;  // offset 0x98
};
}
#endif // XP2 scaffold
