#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaLawgiver.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23db3d0
const char * DiplomacyAgendaLawgiver::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_LAWGIVER"; }

// Linux XP2 RVA 0x23db3e0
void DiplomacyAgendaLawgiver::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23db8e0
bool DiplomacyAgendaLawgiver::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x24389b0
const char * DiplomacyAgendaLawgiver::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_LAWGIVER";
}

// Linux XP2 RVA 0x23db3f0
bool DiplomacyAgendaLawgiver::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = args.GetNumericValue("TopPercentage", 70).AsInt() * 0.01f;
    m_BottomPercentage = args.GetNumericValue("BottomPercentage", 30).AsInt() * 0.01f;
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 8).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", -8).AsInt();
    m_BonusIfNotOriginalOwner = args.GetNumericValue("BonusIfNotOriginalOwner", 50).AsInt();
    return true;
}

} // namespace GameEffects::Effects
