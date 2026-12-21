#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaKaitiakitanga.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23daca0
const char * DiplomacyAgendaKaitiakitanga::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_KAITIAKITANGA"; }

// Linux XP2 RVA 0x23dacb0
void DiplomacyAgendaKaitiakitanga::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23db3c0
bool DiplomacyAgendaKaitiakitanga::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2438980
const char * DiplomacyAgendaKaitiakitanga::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KAITIAKITANGA";
}

// Linux XP2 RVA 0x23dacc0
bool DiplomacyAgendaKaitiakitanga::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = args.GetNumericValue("TopPercentage", 60).AsInt() * 0.01f;
    m_BottomPercentage = args.GetNumericValue("BottomPercentage", 40).AsInt() * 0.01f;
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 8).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", -8).AsInt();
    return true;
}

} // namespace GameEffects::Effects
