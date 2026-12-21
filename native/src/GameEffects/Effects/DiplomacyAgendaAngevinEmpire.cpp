#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaAngevinEmpire.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d9e10
const char * DiplomacyAgendaAngevinEmpire::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ANGEVIN_EMPIRE"; }

// Linux XP2 RVA 0x23d9e20
void DiplomacyAgendaAngevinEmpire::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23da260
bool DiplomacyAgendaAngevinEmpire::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x24388c0
const char * DiplomacyAgendaAngevinEmpire::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ANGEVIN_EMPIRE";
}

// Linux XP2 RVA 0x23d9e30
bool DiplomacyAgendaAngevinEmpire::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_HighPopulationThreshold = args.GetNumericValue("HighPopulationThreshold", 110).AsInt() * 0.01f;
    m_LowPopulationThreshold = args.GetNumericValue("LowPopulationThreshold", 70).AsInt() * 0.01f;
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 8).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", -8).AsInt();
    return true;
}

} // namespace GameEffects::Effects
