#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaTrieuDefender : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2364e40
    static const char * GetTypeName();
    // XP2 declaration 0x2364e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2364e60
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
protected:
    // XP2 declaration 0x2364fd0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2365000
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
public:
    // XP2 declaration 0x2365010
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23650d0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23650e0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23650f0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433fb0
    virtual ~DiplomacyAgendaTrieuDefender();
    // XP2 declaration 0x24dada0
    DiplomacyAgendaTrieuDefender();
private:
    int m_maxBonus;  // 0x78
    int m_maxPenalty;  // 0x7c
    int m_incrementPeace;  // 0x80
    int m_incrementWar;  // 0x84
};

} // namespace xp2::GameEffects::Effects
