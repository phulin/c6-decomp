#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433c60 0x24d4510
class DiplomacyAgendaAmbiorixArmy : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    bool SupportsRemove() const override;
    // XP2 declaration 0x2360070
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    int m_minUnitsNeeded;  // 0x78
    int m_deltaUnits;  // 0x7c
    int m_maxSteps;  // 0x80
    int m_adjustPerStep;  // 0x84
};

} // namespace GameEffects::Effects
