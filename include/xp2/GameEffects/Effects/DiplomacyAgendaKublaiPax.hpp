#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaKublaiPax : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2362870
    static const char * GetTypeName();
    // XP2 declaration 0x2362880
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2362890
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
protected:
    // XP2 declaration 0x2362a50
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2362a80
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
public:
    // XP2 declaration 0x2362a90
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2362d60
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2362d70
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2362d80
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433df0
    virtual ~DiplomacyAgendaKublaiPax();
    // XP2 declaration 0x24d7970
    DiplomacyAgendaKublaiPax();
private:
    int m_topMilitaryBonus;  // 0x78
    int m_topThirdMilitaryBonus;  // 0x7c
    int m_bottomHalfMilitaryPenalty;  // 0x80
    int m_gptBonus;  // 0x84
    int m_gptPenalty;  // 0x88
};

} // namespace xp2::GameEffects::Effects
