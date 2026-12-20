#include "GameCore/City/Transfer.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/AdjustCityInnerDefenseEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "Simulation/CityDefenseAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Stats.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace Simulation::AICities {

CityDefenseAnalysis::CityDefenseAnalysis(const GameCore::City::Instance& city) {
    auto* ai = city.m_pCityBuildAI;
    const auto* district = city.GetDistrict();
    if (!ai || ai->GetCity() != &city || !district || !district->defenses) return;

    const auto& manager = ai->manager();
    const auto& world = manager.roster().player.world;
    const auto& units = world.cities.grants;
    const int owner = city.GetOwner();
    const auto& player = units.game.players.at(owner);
    const auto* sites = city.GetDistricts().production->Roster().sites;
    const auto* production = city.queue.effects.buildings;
    if (sites && sites->city_defenses) defenses = sites->city_defenses(city);
    else if (production && production->defenses) defenses = *production->defenses;
    defenses.free_cities = player.IsFreeCities(units.game.config);
    if (defenses.free_cities) {
        const auto* registry = units.game.components;
        const auto* free = registry ? GameCore::FreeCities::Manager::Get(*registry) : nullptr;
        if (!free) free = world.free_cities;
        if (free) {
            const auto* record = free->GetFreeCityAt(city.GetLocation());
            defenses.free_city_defenses = record ? record->GetUrbanDefenses() : 0;
        } else if (!defenses.free_city_defenses) return;
    } else {
        const auto* cities = player.GetCities();
        const auto* urban = cities && cities->production ? cities->production : world.city_rules.at(owner).buildings;
        if (!urban && production) urban = production->player;
        if (urban) defenses.urban_defenses = urban->GetCityUrbanDefenses();
    }
    const auto* parameters = GameCore::Context::Globals::GetParameters();
    const int minimum = parameters ? parameters->COMBAT_MINIMUM_CITY_STRIKE_STRENGTH() : 0;
    if (!units.players.contains(owner)) return;
    const auto& training = units.players.at(owner);
    const auto* stats = player.GetStats();
    defenses.max_ranged_strength_trained = stats ? stats->GetMaxRangedStrengthTrained(minimum)
                                                  : std::max(training.max_ranged, minimum);
    const auto* service = manager.district_strength;
    if (service && service->outer_strength.empty()) strength.emplace(*service);
    for (const auto& building : GameCore::Definitions::GetBuildingDefinitions()) {
        hitPoints.push_back(building->GetOuterDefenseHitPoints());
        if (strength) walls.push_back(building->GetOuterDefenseStrength());
    }
    if (strength) {
        strength->outer_strength = walls;
        service = &*strength;
    }
    defenses.building_hit_points = hitPoints;
    center.emplace(CityRangeAttack::District{{owner, district->id}, city.GetLocation(), *ai->GetCity(),
        *district->defenses, defenses, {}, district->IsComplete(), district->IsPillaged(), nullptr,
        service});
}

std::optional<int> CityDefenseAnalysis::DefenseStrength(bool ignoreGarrison) const {
    if (!center) return {};
    if (center->combat.hit_points.value_or(0) > 0) {
        const auto* service = center->strength;
        const auto& city = center->city;
        const int owner = defenses.free_cities ? city.identity.original_owner : city.GetOwner();
        if (!service || !service->units.players.contains(owner)) return {};
        const auto& districts = city.GetDistricts();
        if (!districts.GetList().empty() && (!districts.world || !districts.parent)) return {};
        for (const auto id : districts) {
            const auto* work = districts.Find(id);
            if (work && work->IsComplete() && !work->IsPillaged() &&
                static_cast<unsigned>(work->state.type) >= service->city_strength.size()) return {};
        }
    }
    return GameCore::FixedPoint::FromRaw(center->GetDefenseStrength(ignoreGarrison)).AsInt();
}

} // namespace Simulation::AICities

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1590
GameEffectAnalysis::AnalysisData* AdjustCityInnerDefenseEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &InnerDefenseData::m_amount);
}

// Linux XP2 RVA 0x20c1680
bool AdjustCityInnerDefenseEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const InnerDefenseData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    const Simulation::AICities::CityDefenseAnalysis defense{*analysis.City};
    if (!defense.center) return false;
    if (defense.center->Strength() <= 0) return true;
    const auto strength = defense.DefenseStrength(false);
    if (!strength) return false;
    if (*strength > 0) Simulation::YieldAnalysis::Accumulate(analysis, data->m_amount);
    return true;
}

// Linux XP2 RVA 0x20ddd90
AdjustCityInnerDefenseEffect::InnerDefenseData::InnerDefenseData() = default;

// Linux XP2 RVA 0x20e1050
AdjustCityInnerDefenseEffect::InnerDefenseData::~InnerDefenseData() = default;

} // namespace GameCore::AI
