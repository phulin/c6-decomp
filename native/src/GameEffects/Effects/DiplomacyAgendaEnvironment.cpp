#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/DiplomacyAgendaEnvironment.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2361f00
bool GameEffects::Effects::DiplomacyAgendaEnvironment::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2361b00
const char * DiplomacyAgendaEnvironment::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ENVIRONMENT"; }

// Linux XP2 RVA 0x2361b10
void DiplomacyAgendaEnvironment::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2361ef0
bool DiplomacyAgendaEnvironment::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2433d90
const char * DiplomacyAgendaEnvironment::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ENVIRONMENT";
}

// Linux XP2 RVA 0x2361c40
bool DiplomacyAgendaEnvironment::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_iPlotFeatureRemovedValue = args.GetNumericValue("PlotFeatureRemovalValue", 1).AsInt();
    m_iForestPlacedValue = args.GetNumericValue("ForestPlacedValue", 1).AsInt();
    m_iNationalParkConstructedValue = args.GetNumericValue("NationalParkConstructionValue", 1).AsInt();
    m_iMaxDiploMagnitude = args.GetNumericValue("MaxDiploModifierMagnitude", 10).AsInt();
    m_iHighScoreThreshold = args.GetNumericValue("HighThreshold", 5).AsInt();
    m_iLowScoreThreshold = args.GetNumericValue("LowThreshold", -3).AsInt();
    m_iScoreAllowancePerEra = args.GetNumericValue("ScoreAllowancePerEra", 2).AsInt();
    return true;
}

// Linux XP2 RVA 0x2361eb0
bool DiplomacyAgendaEnvironment::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    SetModifierValue(CalculateScore(object->GetID()));
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects
