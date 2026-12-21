#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/DiplomacyAgendaEthiopianHighlands.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x235fdb0
bool GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235f910
const char * DiplomacyAgendaEthiopianHighlands::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ETHIOPIAN_HIGHLANDS"; }

// Linux XP2 RVA 0x235f920
void DiplomacyAgendaEthiopianHighlands::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235faf0
const char * DiplomacyAgendaEthiopianHighlands::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int value = int(other) == -1 ? 0 : GetCurrentValue(other);
    if (value >= m_iHighScoreThreshold) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ETHIOPIAN_HIGHLANDS_POSITIVE";
    if (value <= m_iLowScoreThreshold) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ETHIOPIAN_HIGHLANDS_NEGATIVE";
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ETHIOPIAN_HIGHLANDS";
}

// Linux XP2 RVA 0x235fd90
bool DiplomacyAgendaEthiopianHighlands::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x235f930
bool DiplomacyAgendaEthiopianHighlands::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_nearHillsPenalty = args.GetNumericValue("NearHillsPenalty", 3).AsInt();
    m_offHillsBonus = args.GetNumericValue("MinWarLengthTuns", 3).AsInt();
    m_iMaxDiploMagnitude = args.GetNumericValue("MaxDiploModifierMagnitude", 25).AsInt();
    m_iHighScoreThreshold = args.GetNumericValue("HighThreshold", 5).AsInt();
    m_iLowScoreThreshold = args.GetNumericValue("LowThreshold", -5).AsInt();
    return true;
}

// Linux XP2 RVA 0x235fd50
bool DiplomacyAgendaEthiopianHighlands::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    SetModifierValue(CalculateScore(object->GetID()));
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects
