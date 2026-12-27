#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class DiplomacyAgendaAmbiorixArmy final : public GameEffects::Effects::DiplomacySimpleEffect {
    int m_minUnitsNeeded;
    int m_deltaUnits;
    int m_maxSteps;
    int m_adjustPerStep;
public:
    // XP2 declaration 0x235fe10
    static const char * GetTypeName();
    // XP2 declaration 0x235fe20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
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
private:
    // XP2 declaration 0x235fe30
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
