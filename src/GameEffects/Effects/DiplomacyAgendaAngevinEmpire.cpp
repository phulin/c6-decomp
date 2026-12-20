#include "Simulation/Score/Player.hpp"
#include "GameEffects/Effects/DiplomacyAgendaAngevinEmpire.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d9e10
const char* DiplomacyAgendaAngevinEmpire::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ANGEVIN_EMPIRE"; }

// Linux XP2 RVA 0x23d9e20
void DiplomacyAgendaAngevinEmpire::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d9e30
bool DiplomacyAgendaAngevinEmpire::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_HighPopulationThreshold = GameCore::FixedPoint::AsInt(args.GetNumericValue("HighPopulationThreshold", 110 * 256)) * 0.01f;
    m_LowPopulationThreshold = GameCore::FixedPoint::AsInt(args.GetNumericValue("LowPopulationThreshold", 70 * 256)) * 0.01f;
    m_TopRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopRankingDiploMod", 8 * 256));
    m_BottomRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomRankingDiploMod", -8 * 256));
    return true;
}

// Linux XP2 RVA 0x23d9fc0
bool DiplomacyAgendaAngevinEmpire::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    if (object->game->GetPlayerManager().IsMajor(object->GetID()) && GetOwner()->GetCities()->Size()) {
        const auto& params = *GameCore::Context::Globals::GetParameters();
        const int range = params.DIPLOMACY_ADJACENT_EMPIRE_RANGE();
        const int required = params.DIPLOMACY_ADJACENT_EMPIRE_CITIES_REQUIRED();
        const auto& ours = *GetOwner()->GetCities();
        const int average = int(unsigned(GetOwner()->GetStats()->score->GetPopulation()) / ours.Size());
        int count = 0;
        unsigned population = 0;
        const auto& theirs = *object->GetCities();
        for (auto city = theirs.Begin(); city != theirs.End(); ++city) {
            int nearby = 0;
            for (auto home = ours.Begin(); home != ours.End(); ++home) {
                nearby += GameCore::Context::Globals::GetMap()->GetPlotDistance(
                    home->second.GetLocation(), city->second.GetLocation()) <= range;
            }
            if (nearby >= required) {
                ++count;
                population += city->second.city.GetPopulation();
            }
        }
        if (count) {
            const float ratio = float(int(population) / count) / average;
            if (ratio > m_HighPopulationThreshold) value = m_TopRankingDiploMod;
            else if (ratio < m_LowPopulationThreshold) value = m_BottomRankingDiploMod;
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23da260
bool DiplomacyAgendaAngevinEmpire::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x24388c0
const char * DiplomacyAgendaAngevinEmpire::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ANGEVIN_EMPIRE";
}

} // namespace GameEffects::Effects
