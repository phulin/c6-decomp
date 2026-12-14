#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaOpportunist : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23639a0
    static const char * GetTypeName();
    // XP2 declaration 0x23639b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2363a70
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2363aa0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2363c10
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2363cc0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2363cd0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2433ed0
    virtual ~DiplomacyAgendaOpportunist();
    // XP2 declaration 0x24d90a0
    DiplomacyAgendaOpportunist();
private:
    int m_iRecentSurpriseWarBonus;  // 0x78
    int m_iSurpriseWarDegradeTurns;  // 0x7c
    int m_iEachSurpriseWarBonus;  // 0x80
    int m_iNeverSurpriseWarPenalty;  // 0x84
};

} // namespace xp2::GameEffects::Effects
