#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaQueenNile : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2364970
    static const char * GetTypeName();
    // XP2 declaration 0x2364980
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2364990
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2364b20
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2364d10
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2364d20
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2364d30
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433f80
    virtual ~DiplomacyAgendaQueenNile();
protected:
    // XP2 declaration 0x2433fa0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x24da7d0
    DiplomacyAgendaQueenNile();
private:
    float m_TopMilitaryPercentage;  // 0x78
    float m_EquivalentMilitaryPercentage;  // 0x7c
    unsigned int m_TopMilitaryBonus;  // 0x80
    unsigned int m_BetterMilitaryBonus;  // 0x84
};

} // namespace xp2::GameEffects::Effects
