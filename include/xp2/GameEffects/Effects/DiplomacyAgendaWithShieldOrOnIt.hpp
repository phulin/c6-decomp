#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaWithShieldOrOnIt : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2365140
    static const char * GetTypeName();
    // XP2 declaration 0x2365150
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2365160
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
protected:
    // XP2 declaration 0x2365480
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23654d0
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
public:
    // XP2 declaration 0x2365970
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23659c0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23659d0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23659e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433fd0
    virtual ~DiplomacyAgendaWithShieldOrOnIt();
    // XP2 declaration 0x24db370
    DiplomacyAgendaWithShieldOrOnIt();
private:
    int m_iWentToWarBonus;  // 0x78
    int m_iMinWarLengthTurns;  // 0x7c
    int m_iAvoidedWarPenalty;  // 0x80
    int m_iturnsToRampAWP;  // 0x84
    int m_iPaidForPeacePenalty;  // 0x88
    int m_iturnsToFadeP4P;  // 0x8c
    int m_iMaxDiploMagnitude;  // 0x90
    int m_iHighScoreThreshold;  // 0x94
    int m_iLowScoreThreshold;  // 0x98
};

} // namespace xp2::GameEffects::Effects
