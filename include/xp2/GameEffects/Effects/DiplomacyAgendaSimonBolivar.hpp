#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaSimonBolivar : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23d9a00
    static const char * GetTypeName();
    // XP2 declaration 0x23d9a10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23d9a20
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x23d9ba0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23d9da0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23d9db0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23d9dc0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2438870
    virtual ~DiplomacyAgendaSimonBolivar();
protected:
    // XP2 declaration 0x2438890
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x2618a00
    DiplomacyAgendaSimonBolivar();
private:
    unsigned int m_MinPromotedUnits;  // 0x78
    GameCore::FixedPoint m_PercentageDiffPerStep;  // 0x7c
    unsigned int m_NumSteps;  // 0x80
    int m_ScorePerStep;  // 0x84
};

} // namespace xp2::GameEffects::Effects
