#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaShortLifeGlory : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23ac340
    static const char * GetTypeName();
    // XP2 declaration 0x23ac350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x23ac360
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23ac390
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x23ac550
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23ac620
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23ac630
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23ac640
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2436ad0
    virtual ~DiplomacyAgendaShortLifeGlory();
    // XP2 declaration 0x259c690
    DiplomacyAgendaShortLifeGlory();
private:
    int m_iMajorWarBonus;  // 0x78
    int m_iEachWarDeclaredBonus;  // 0x7c
    int m_iMaxWarDeclaredBonus;  // 0x80
    int m_iNotAtWarPenalty;  // 0x84
    int m_iSinceWarPenaltyTurns;  // 0x88
};

} // namespace xp2::GameEffects::Effects
