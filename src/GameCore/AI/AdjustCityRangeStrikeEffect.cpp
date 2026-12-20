#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/AI/AdjustCityRangeStrikeEffect.hpp"

#include "GameCore/City/Districts.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c20f0
GameEffectAnalysis::AnalysisData* AdjustCityRangeStrikeEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<CityRangeStrikeData>();
    data->m_multiplier = amount;
    return data.release();
}

// Linux XP2 RVA 0x20c21e0
bool AdjustCityRangeStrikeEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityRangeStrikeData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    const auto& city = *analysis.City;
    const auto* district = city.GetDistrict();
    if (!district || !district->defenses) return true;
    const auto* sites = city.GetDistricts().production->Roster().sites;
    const auto defenses = sites && sites->city_defenses ? sites->city_defenses(city) : Simulation::CityDefenses{};
    const int outer = city.turn.combat.GetOuterDefenseHitPoints(defenses, city.GetBuildings());
    const auto attack = district->defenses->GetAttackStrength(false, outer, defenses.max_ranged_strength_trained,
                                                             city.turn.combat);
    const int strength = FixedPoint::FromRaw(attack).AsInt();
    if (strength > 0)
        Simulation::YieldAnalysis::Accumulate(analysis, int(unsigned(strength) * unsigned(data->m_multiplier)) / 100);
    return true;
}

// Linux XP2 RVA 0x20dde70
AdjustCityRangeStrikeEffect::CityRangeStrikeData::CityRangeStrikeData() = default;

// Linux XP2 RVA 0x20e1130
AdjustCityRangeStrikeEffect::CityRangeStrikeData::~CityRangeStrikeData() = default;

} // namespace GameCore::AI
