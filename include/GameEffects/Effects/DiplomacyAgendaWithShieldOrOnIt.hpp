#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433fd0 0x24db370
class DiplomacyAgendaWithShieldOrOnIt : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
protected:
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
public:
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    bool SupportsRemove() const override;
    // XP2 declaration 0x23659e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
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

} // namespace GameEffects::Effects
