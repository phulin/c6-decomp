#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/AI/AdjustBuildingProductionEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bdc00
GameEffectAnalysis::AnalysisData* AdjustBuildingProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto& buildings = Definitions::GetBuildingDefinitions();
    const auto building = processor.GetDefinitionIndex("BuildingType", buildings, UINT32_MAX);
    const auto& districts = Definitions::GetDistrictDefinitions();
    const auto district = processor.GetDefinitionIndex("DistrictType", districts, UINT32_MAX);
    if (building == UINT32_MAX && district == UINT32_MAX) return nullptr;
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    auto data = std::make_unique<BuildingProductionData>();
    data->m_multiplier = float(amount) * 0.01f;
    data->m_building = BuildingTypes(int(building));
    data->m_district = DistrictTypes(int(district));
    const auto index = [](const auto* row) { return row ? int(row->GetCollectionIndex()) : -1; };
    const auto prerequisites = [&](const auto& row) {
        data->m_requiredTech = TechTypes(index(row.GetPrereqTechReference()));
        data->m_requiredCivic = CivicTypes(index(row.GetPrereqCivicReference()));
    };
    data->m_alreadyBuilt = false;
    if (building != UINT32_MAX) {
        const auto& row = *buildings.At(building);
        data->m_requiredDistrict = DistrictTypes(index(row.GetPrereqDistrictReference()));
        prerequisites(row);
        data->m_requiresPlacement = row.IsRequiresPlacement();
        if (row.GetMaxWorldInstances() > 0) {
            const auto* game = Context::Globals::GetGame();
            const auto* stats = game && game->components ? Game::Stats::Get(*game->components) : nullptr;
            if (!stats) throw std::logic_error("building production analysis needs global building counts");
            data->m_alreadyBuilt = stats->buildings.GetNumBuildings(int(building)) >= row.GetMaxWorldInstances();
        }
    } else {
        data->m_requiredDistrict = DistrictTypes{-1};
        prerequisites(*districts.At(district));
        data->m_requiresPlacement = true;
    }
    return data.release();
}

// Linux XP2 RVA 0x20bdf20
bool AdjustBuildingProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const BuildingProductionData*>(baseData);
    if (!data || !analysis.Player) return false;
    if (!analysis.City) return true;
    const auto& city = *analysis.City;
    const auto& player = *analysis.Player;
    const auto* districts = city.GetDistricts().production;
    const auto* build = city.HasCityBuildAI() ? &city.GetCityBuildAI() : nullptr;
    const int building = int(data->m_building);
    const int district = int(data->m_district);
    const bool forBuilding = building != -1 && !city.GetBuildings().HasBuilding(building);
    if (forBuilding) {
        if (data->m_alreadyBuilt) return true;
        if (data->m_requiredDistrict != DistrictTypes{-1} &&
            (!districts || !districts->GetDistrict(int(data->m_requiredDistrict), false))) return true;
        if (data->m_requiresPlacement && (!build || !build->GetBestLocationFor(data->m_building, nullptr, nullptr)))
            return true;
    } else if (district == -1 || (districts && districts->GetDistrict(district, true))) {
        return true;
    }

    const auto tech = data->m_requiredTech;
    const auto civic = data->m_requiredCivic;
    if (tech != TechTypes{-1} && (!player.research_ai || !player.GetResearchAI().HasAnalysis(tech))) return false;
    const int science = tech == TechTypes{-1} ? 0 : player.GetResearchAI().EstimatedTurnsToResearch(tech);
    if (civic != CivicTypes{-1} && (!player.culture_ai || !player.GetCultureAI().HasAnalysis(civic))) return false;
    const int culture = civic == CivicTypes{-1} ? 0 : player.GetCultureAI().EstimatedTimeToResearch(civic);
    const int start = int(unsigned(analysis.StartTurn) + unsigned(std::max(science, culture)));
    if (start >= analysis.TimeHorizon) return true;

    const auto& queue = city.queue;
    const auto* rates = city.yields ? &*city.yields : build ? build->yields : nullptr;
    if (!rates) return false;
    int baseline, adjusted, cost, denominator;
    if (forBuilding) {
        const auto* catalog = queue.effects.buildings;
        if (!build || !catalog || unsigned(building) >= catalog->definitions.size()) return false;
        const auto turns = [&](FixedPoint bonus) {
            return queue.GetTurnsLeft({Simulation::ProductionKind::building, building},
                catalog->definitions[building].rules, rates->GetProductionYield(0xd8a30267u), bonus.GetRaw());
        };
        baseline = turns({});
        adjusted = turns(data->m_multiplier);
        // The original calls OddsOfBuilding but never reads its result.
        (void)build->OddsOfBuilding(data->m_building, analysis.TimeHorizon);
        cost = Definitions::GetBuildingDefinitions().At(building)->GetCost();
        denominator = std::max(1, int(unsigned(baseline) * unsigned(adjusted)));
    } else {
        if (!districts) return false;
        const auto turns = [&](FixedPoint bonus) {
            return std::max(1, queue.GetTurnsLeft({Simulation::ProductionKind::district, district}, {},
                rates->GetProductionYield(0x080d3734u), bonus.GetRaw()));
        };
        baseline = turns({});
        adjusted = turns(data->m_multiplier);
        cost = districts->Roster().GetCost(district);
        denominator = int(std::max(1u, unsigned(baseline) * unsigned(adjusted)));
    }
    const auto saved = FixedPoint{int(unsigned(baseline) - unsigned(adjusted))};
    const auto income = FixedPoint{cost} * saved / FixedPoint{denominator};
    const int finish = std::min(analysis.TimeHorizon, int(unsigned(start) + unsigned(adjusted)));
    const FixedPoint rate{analysis.DiscountRate};
    const auto endValue = ValueManager::DiscountIncomeStream(income, rate, finish);
    const auto startValue = ValueManager::DiscountIncomeStream(income, rate, start);
    const auto production = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    const auto value = ValueManager::NormalizeYields(endValue - startValue, production, nullptr);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dd850
AdjustBuildingProductionEffect::BuildingProductionData::BuildingProductionData() = default;

// Linux XP2 RVA 0x20e0d30
AdjustBuildingProductionEffect::BuildingProductionData::~BuildingProductionData() = default;

} // namespace GameCore::AI
