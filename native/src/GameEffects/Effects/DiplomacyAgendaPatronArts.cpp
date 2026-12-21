#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaPatronArts.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23db8f0
const char * DiplomacyAgendaPatronArts::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_PATRON_OF_ARTS"; }

// Linux XP2 RVA 0x23db900
void DiplomacyAgendaPatronArts::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dbc60
bool DiplomacyAgendaPatronArts::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x24389e0
const char * DiplomacyAgendaPatronArts::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_PATRON_OF_ARTS";
}

// Linux XP2 RVA 0x23db910
bool DiplomacyAgendaPatronArts::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = args.GetNumericValue("TopPercentage", 70).AsInt() * 0.01f;
    m_BottomPercentage = args.GetNumericValue("BottomPercentage", 30).AsInt() * 0.01f;
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", -8).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", 8).AsInt();
    return true;
}

} // namespace GameEffects::Effects
