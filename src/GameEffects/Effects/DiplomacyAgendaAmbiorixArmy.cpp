#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/DiplomacyAgendaAmbiorixArmy.hpp"
#include "FixedPointT.hpp"
#include "FixedPointT.inl"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaAmbiorixArmy.cpp.h"

// Linux XP2 RVA 0x2360060
bool GameEffects::Effects::DiplomacyAgendaAmbiorixArmy::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235fe10
const char * DiplomacyAgendaAmbiorixArmy::GetTypeName() { return "EFFECT_PLAYER_DIPLOMACY_AGENDA_COMPARE_ARMY_SIZE"; }

// Linux XP2 RVA 0x235fe20
void DiplomacyAgendaAmbiorixArmy::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2360050
bool DiplomacyAgendaAmbiorixArmy::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x23600c0
const char * DiplomacyAgendaAmbiorixArmy::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    int curVal = 0;
    if (int(other) != -1) curVal = GetCurrentValue(other);
    if (curVal > 0) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AMBIORIX_ARMY_POSITIVE";
    if (curVal < 0) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AMBIORIX_ARMY_NEGATIVE";
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AMBIORIX_ARMY";
}

// Linux XP2 RVA 0x235fe30
bool DiplomacyAgendaAmbiorixArmy::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_minUnitsNeeded = args.GetNumericValue("MinUnitsNeeded", 5).AsInt();
    m_deltaUnits = args.GetNumericValue("DeltaUnits", 5).AsInt();
    if (m_deltaUnits <= 0) m_deltaUnits = 1;
    m_maxSteps = args.GetNumericValue("MaxSteps", 4).AsInt();
    m_adjustPerStep = args.GetNumericValue("AdjustPerStep", 4).AsInt();
    return true;
}

// Linux XP2 RVA 0x235ffb0
bool DiplomacyAgendaAmbiorixArmy::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const int ours = GetOwner()->GetStats().GetNumCombatUnits();
    if (m_deltaUnits <= 0) m_deltaUnits = 1;
    const int theirs = object->GetStats().GetNumCombatUnits();
    int value = 0;
    if (ours >= m_minUnitsNeeded || theirs >= m_minUnitsNeeded) {
        const int steps = int(unsigned(theirs) - unsigned(ours)) / m_deltaUnits;
        const int minimum = int(0u - m_maxSteps);
        value = int(unsigned(std::min(m_maxSteps, std::max(minimum, steps))) * m_adjustPerStep);
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}


// Linux XP2 RVA 0x2360070
void DiplomacyAgendaAmbiorixArmy::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaAmbiorixArmy.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>> autoregDiplomacyAgendaAmbiorixArmy;
}
