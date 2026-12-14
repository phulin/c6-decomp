#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaLastVikingKing : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2362dd0
    static const char * GetTypeName();
    // XP2 declaration 0x2362de0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2362df0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2362f80
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23631b0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23631c0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23631d0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433e10
    virtual ~DiplomacyAgendaLastVikingKing();
protected:
    // XP2 declaration 0x2433e30
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x24d7f40
    DiplomacyAgendaLastVikingKing();
private:
    float m_TopMilitaryPercentage;  // 0x78
    float m_EquivalentMilitaryPercentage;  // 0x7c
    unsigned int m_TopMilitaryBonus;  // 0x80
    unsigned int m_BetterMilitaryBonus;  // 0x84
};

} // namespace xp2::GameEffects::Effects
