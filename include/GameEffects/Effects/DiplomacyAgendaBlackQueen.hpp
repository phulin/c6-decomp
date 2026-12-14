#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433ce0
class DiplomacyAgendaBlackQueen : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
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
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2360fd0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2360fe0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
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

} // namespace GameEffects::Effects
