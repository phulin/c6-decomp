#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaOptimusPrinceps : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2363ce0
    static const char * GetTypeName();
    // XP2 declaration 0x2363cf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2363d00
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2363e90
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2364070
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2364080
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2364090
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433ef0
    virtual ~DiplomacyAgendaOptimusPrinceps();
protected:
    // XP2 declaration 0x2433f10
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x24d9670
    DiplomacyAgendaOptimusPrinceps();
private:
    float m_TopTerritoryPercentage;  // 0x78
    float m_EquivalentTerritoryPercentage;  // 0x7c
    unsigned int m_TopTerritoryBonus;  // 0x80
    unsigned int m_BetterTerritoryBonus;  // 0x84
};

} // namespace xp2::GameEffects::Effects
