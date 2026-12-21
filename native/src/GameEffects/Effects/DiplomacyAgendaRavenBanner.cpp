#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaRavenBanner.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dbc70
const char * DiplomacyAgendaRavenBanner::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_RAVEN_BANNER"; }

// Linux XP2 RVA 0x23dbc80
void DiplomacyAgendaRavenBanner::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dbfe0
bool DiplomacyAgendaRavenBanner::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2438a10
const char * DiplomacyAgendaRavenBanner::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_RAVEN_BANNER";
}

// Linux XP2 RVA 0x23dbc90
bool DiplomacyAgendaRavenBanner::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = args.GetNumericValue("TopPercentage", 70).AsInt() * 0.01f;
    m_BottomPercentage = args.GetNumericValue("BottomPercentage", 30).AsInt() * 0.01f;
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 8).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", -8).AsInt();
    return true;
}

} // namespace GameEffects::Effects
