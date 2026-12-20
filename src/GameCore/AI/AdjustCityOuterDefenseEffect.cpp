#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/AI/AdjustCityOuterDefenseEffect.hpp"

#include "GameCore/City/Districts.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1720
GameEffectAnalysis::AnalysisData* AdjustCityOuterDefenseEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<OuterDefenseData>();
    data->m_multiplier = amount;
    return data.release();
}

// Linux XP2 RVA 0x20c1810
bool AdjustCityOuterDefenseEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const OuterDefenseData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    const auto& city = *analysis.City;
    const auto* district = city.GetDistrict();
    if (!district || !district->defenses) return true;
    const auto* sites = city.GetDistricts().production->Roster().sites;
    const auto defenses = sites && sites->city_defenses ? sites->city_defenses(city) : Simulation::CityDefenses{};
    const int outer = city.turn.combat.GetOuterDefenseHitPoints(defenses, city.GetBuildings());
    if (district->defenses->HasWalls(outer))
        Simulation::YieldAnalysis::Accumulate(analysis, data->m_multiplier);
    return true;
}

// Linux XP2 RVA 0x20dddb0
AdjustCityOuterDefenseEffect::OuterDefenseData::OuterDefenseData() = default;

// Linux XP2 RVA 0x20e1070
AdjustCityOuterDefenseEffect::OuterDefenseData::~OuterDefenseData() = default;

} // namespace GameCore::AI
