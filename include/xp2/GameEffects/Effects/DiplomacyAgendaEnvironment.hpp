#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaEnvironment : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2361b00
    static const char * GetTypeName();
    // XP2 declaration 0x2361b10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2361b20
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
    // XP2 declaration 0x2361c40
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2361eb0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2361ef0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2361f00
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2361f10
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433d70
    virtual ~DiplomacyAgendaEnvironment();
protected:
    // XP2 declaration 0x2433d90
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x24d6800
    DiplomacyAgendaEnvironment();
private:
    int m_iPlotFeatureRemovedValue;  // 0x78
    int m_iNationalParkConstructedValue;  // 0x7c
    int m_iForestPlacedValue;  // 0x80
    int m_iMaxDiploMagnitude;  // 0x84
    int m_iHighScoreThreshold;  // 0x88
    int m_iLowScoreThreshold;  // 0x8c
    int m_iScoreAllowancePerEra;  // 0x90
};

} // namespace xp2::GameEffects::Effects
