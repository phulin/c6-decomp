#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaEthiopianHighlands : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x235f910
    static const char * GetTypeName();
    // XP2 declaration 0x235f920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x235f930
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
protected:
    // XP2 declaration 0x235faf0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x235fb40
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
public:
    // XP2 declaration 0x235fd50
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x235fd90
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x235fdb0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x235fdc0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433c40
    virtual ~DiplomacyAgendaEthiopianHighlands();
    // XP2 declaration 0x24d3f40
    DiplomacyAgendaEthiopianHighlands();
private:
    int m_nearHillsPenalty;  // 0x78
    int m_offHillsBonus;  // 0x7c
    int m_iMaxDiploMagnitude;  // 0x80
    int m_iHighScoreThreshold;  // 0x84
    int m_iLowScoreThreshold;  // 0x88
};

} // namespace xp2::GameEffects::Effects
