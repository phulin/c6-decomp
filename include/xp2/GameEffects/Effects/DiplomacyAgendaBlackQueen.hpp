#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaBlackQueen : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2360bb0
    static const char * GetTypeName();
    // XP2 declaration 0x2360bc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2360bd0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2360d00
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
private:
    // XP2 declaration 0x2360ed0
    int GetEspionageStrength(GameCore::PlayerTypes ePlayer);
public:
    // XP2 declaration 0x2360fc0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2360fd0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2360fe0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433ce0
    virtual ~DiplomacyAgendaBlackQueen();
protected:
    // XP2 declaration 0x2433d00
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x24d5690
    DiplomacyAgendaBlackQueen();
private:
    float m_TopEspionagePercentage;  // 0x78
    unsigned int m_TopEspionageBonus;  // 0x7c
    int m_SpyStrengthMultiplier;  // 0x80
};

} // namespace xp2::GameEffects::Effects
