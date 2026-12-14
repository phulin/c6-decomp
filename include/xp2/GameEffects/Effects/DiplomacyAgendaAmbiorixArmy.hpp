#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaAmbiorixArmy : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x235fe10
    static const char * GetTypeName();
    // XP2 declaration 0x235fe20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x235fe30
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x235ffb0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2360050
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2360060
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2360070
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x23600c0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x2433c60
    virtual ~DiplomacyAgendaAmbiorixArmy();
    // XP2 declaration 0x24d4510
    DiplomacyAgendaAmbiorixArmy();
private:
    int m_minUnitsNeeded;  // 0x78
    int m_deltaUnits;  // 0x7c
    int m_maxSteps;  // 0x80
    int m_adjustPerStep;  // 0x84
};

} // namespace xp2::GameEffects::Effects
