#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaOptimusPrinceps.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2364080
bool GameEffects::Effects::DiplomacyAgendaOptimusPrinceps::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2363ce0
const char * DiplomacyAgendaOptimusPrinceps::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_OPTIMUS_PRINCEPS"; }

// Linux XP2 RVA 0x2363cf0
void DiplomacyAgendaOptimusPrinceps::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2364070
bool DiplomacyAgendaOptimusPrinceps::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433f10
const char * DiplomacyAgendaOptimusPrinceps::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_OPTIMUS_PRINCEPS";
}

// Linux XP2 RVA 0x2363d00
bool DiplomacyAgendaOptimusPrinceps::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopTerritoryPercentage = args.GetNumericValue("TopTerritoryPercentage", 25).AsInt() * 0.01f;
    m_TopTerritoryBonus = args.GetNumericValue("TopTerritoryBonus", 8).AsInt();
    m_EquivalentTerritoryPercentage = args.GetNumericValue("EquivalentTerritoryPercentage", 20).AsInt() * 0.01f;
    m_BetterTerritoryBonus = args.GetNumericValue("BetterTerritoryBonus", 5).AsInt();
    return true;
}

} // namespace GameEffects::Effects
