#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_AmbiorixArmy.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235fe10
const char * DiplomacyAgendaAmbiorixArmy::GetTypeName() { return "EFFECT_PLAYER_DIPLOMACY_AGENDA_COMPARE_ARMY_SIZE"; }

// Linux XP2 RVA 0x235fe20
void DiplomacyAgendaAmbiorixArmy::GetTypeInfo(GameEffects::TypeInfo &) {}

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
    int diploAdjustment = 0;
    const auto& owner = GetOwner();
    int numUnitsOwned = owner->GetStats().GetNumCombatUnits();
    if (m_deltaUnits <= 0) m_deltaUnits = 1;
    int numObjectUnits = object->GetStats().GetNumCombatUnits();
    if (numUnitsOwned >= m_minUnitsNeeded || numObjectUnits >= m_minUnitsNeeded) {
        int steps = (numObjectUnits - numUnitsOwned) / m_deltaUnits;
        steps = std::min(m_maxSteps, std::max(-m_maxSteps, steps));
        diploAdjustment = steps * m_adjustPerStep;
    }

    SetModifierValue(diploAdjustment);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x2360050
bool DiplomacyAgendaAmbiorixArmy::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x2360060
bool GameEffects::Effects::DiplomacyAgendaAmbiorixArmy::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2360070
void DiplomacyAgendaAmbiorixArmy::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

// Linux XP2 RVA 0x23600c0
const char * DiplomacyAgendaAmbiorixArmy::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    int curVal = 0;
    if (int(other) != -1) curVal = GetCurrentValue(other);
    if (curVal > 0) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AMBIORIX_ARMY_POSITIVE";
    if (curVal < 0) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AMBIORIX_ARMY_NEGATIVE";
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AMBIORIX_ARMY";
}

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>> autoregDiplomacyAgendaAmbiorixArmy;

} // namespace
