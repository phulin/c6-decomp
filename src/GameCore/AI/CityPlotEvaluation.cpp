#include "GameCore/City/Transfer.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/AI/CityPlotEvaluation.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include <optional>

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameCore::AI {

// 0x1fd769d..0x1fd7848 precedes the location test. The job owns no
// scores, and each placed evaluator borrows one row of this city archive.
void CityBuild::resetEvaluationStorage() {
    const auto count = Simulation::FoundCity::CityHexspace::GetNumPlots();
    plots.clear();
    evaluators.clear();
    evaluators.reserve(count);
    for (unsigned i = 0; i < count; ++i) evaluators.emplace_back();
    m_districtEvaluations.edit().assign(count * m_numDistricts.m_value, FixedPoint{});
    m_buildingEvaluations.edit().assign(count * m_numBuildings.m_value, FixedPoint{});
    m_improvementEvaluations.edit().assign(count * m_numImprovements.m_value, FixedPoint{});
    m_unitEvaluations.edit().assign(Definitions::GetUnitDefinitions().GetCount(), FixedPoint{});
    m_cachedUnitEvaluations.edit().assign(Definitions::GetUnitDefinitions().GetCount(), FixedPoint{});
    m_projectEvaluations.edit().assign(Definitions::GetProjectDefinitions().GetCount(), FixedPoint{});
    m_reservations.edit().assign(count, CityPlotReservationInfo{});
    m_unimprovedResources.edit().assign(Definitions::GetResourceDefinitions().GetCount(), 0);
}

// Linux XP2 RVA 0x1fd7bc0
void CityBuild::InitializePlotAnalyzers() {
    using Hex = Simulation::FoundCity::CityHexspace;
    const auto& record = city();
    auto& world = manager().roster().player.world.cities;
    const auto& owner = world.grants.game.players.at(record.GetOwner());
    m_cityPlanner = owner.grand_strategic_ai ? &owner.GetGrandStrategicAI().GetCityPlanner() : nullptr;
    const auto level = world.grants.game.GetConfiguration(record.GetOwner()).level;
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions() ||
        !Definitions::GetCivilizationLevelDefinitions().Find(level)) return;

    const auto count = Hex::GetNumPlots();
    // Standalone analysis may be requested after definitions have changed.
    // A normal placement or archive rebind must retain existing reservations.
    if (evaluators.size() != count || m_numDistricts.m_value != Definitions::GetDistrictDefinitions().GetCount() ||
        m_numBuildings.m_value != Definitions::GetBuildingDefinitions().GetCount() ||
        m_numImprovements.m_value != Definitions::GetImprovementDefinitions().GetCount() ||
        m_districtEvaluations.m_value.size() != count * m_numDistricts.m_value ||
        m_buildingEvaluations.m_value.size() != count * m_numBuildings.m_value ||
        m_improvementEvaluations.m_value.size() != count * m_numImprovements.m_value ||
        m_unitEvaluations.m_value.size() != Definitions::GetUnitDefinitions().GetCount() ||
        m_projectEvaluations.m_value.size() != Definitions::GetProjectDefinitions().GetCount() ||
        m_unimprovedResources.m_value.size() != Definitions::GetResourceDefinitions().GetCount()) {
        m_numDistricts.edit() = Definitions::GetDistrictDefinitions().GetCount();
        m_numBuildings.edit() = Definitions::GetBuildingDefinitions().GetCount();
        m_numImprovements.edit() = Definitions::GetImprovementDefinitions().GetCount();
        resetEvaluationStorage();
    } else if (!plots.empty()) {
        // Discard borrowed rows, including unused entries on clipped rings.
        evaluators.clear();
        for (unsigned i = 0; i < count; ++i) evaluators.emplace_back();
    }
    auto& districtValues = m_districtEvaluations.edit();
    auto& buildingValues = m_buildingEvaluations.edit();
    auto& improvementValues = m_improvementEvaluations.edit();
    auto& unitValues = m_unitEvaluations.edit();
    auto& projectValues = m_projectEvaluations.edit();
    auto& reservations = m_reservations.edit();
    int data = 0;
    for (unsigned index = 0; index < count; ++index) {
        if (!Hex::GetPlotFromCityIndex(*world.grants.game.map, record, index)) continue;
        auto& evaluator = evaluators[data];
        evaluator.build = this;
        evaluator.Initialize(&record, index, data, districtValues.data(), buildingValues.data(),
            improvementValues.data(), unitValues.data(), projectValues.data(), reservations.data());
        ++data;
    }
    plots.clear();
    plots.resize(data);
    for (auto& evaluator : evaluators) {
        evaluator.FindNeighbors(evaluators);
        if (evaluator.GetEvaluation().Location.IsValid()) evaluator.Publish();
    }
    if (evaluation.plots != &evaluators) evaluation.Initialize(evaluators);
}

void CityPlotEvaluation::Publish() const {
    if (!build) return;
    const auto& info = m_evaluation;
    auto& result = build->plots.at(data_index);
    result.location = info.Location;
    result.owned = info.Owned;
    result.can_purchase = info.CanPurchase;
    result.can_build_district = info.CanBuildDistrict;
    result.can_improve = info.CanBuildImprovement;
    result.can_place_building = info.CanPlaceBuilding;
    result.resource = static_cast<int>(info.Resource);
    result.feature = static_cast<int>(info.Feature);
    result.reservation = {info.Reservation->Controller, info.Reservation->Value.GetRaw(), info.Reservation->Tag};
    const auto copy = [](auto& target, const auto* source, unsigned count) {
        target.resize(count);
        for (unsigned i = 0; i < count; ++i) target[i] = source[i].GetRaw();
    };
    copy(result.districts_q8, info.DistrictPresentValue, Definitions::GetDistrictDefinitions().GetCount());
    copy(result.improvements_q8, info.ImprovementPresentValue, Definitions::GetImprovementDefinitions().GetCount());
    copy(result.buildings_q8, info.BuildingAdjacencyBonuses, Definitions::GetBuildingDefinitions().GetCount());
}

namespace {

std::optional<int> prerequisiteTurns(const Player::Instance& owner,
    const Simulation::Initialization::StartingGrants& grants, int tech, int civic) {
    int techTurns = 0, civicTurns = 0;
    if (tech != -1) {
        if (owner.research_ai && owner.GetResearchAI().HasAnalysis(TechTypes{tech}))
            techTurns = owner.GetResearchAI().EstimatedTurnsToResearch(TechTypes{tech});
        else if (!owner.GetTechs() || !grants.techs.GetTechNode(tech) ||
                 !owner.GetTechs()->HasTech(grants.techs, tech)) return std::nullopt;
    }
    if (civic != -1) {
        if (owner.culture_ai && owner.GetCultureAI().HasAnalysis(CivicTypes{civic}))
            civicTurns = owner.GetCultureAI().EstimatedTimeToResearch(CivicTypes{civic});
        else if (!owner.GetCulture() || !grants.civics.GetCivicNode(civic) ||
                 !owner.GetCulture()->HasCivic(grants.civics, civic)) return std::nullopt;
    }
    return std::max(techTurns, civicTurns);
}

bool meetsProjectPrerequisites(const Definition::Project& row, const City::Instance& city,
                               const Player::Instance& owner, const City::Placement& world) {
    const auto& work = *city.queue.effects.projects;
    const auto* stats = owner.GetStats();
    const auto& completed = stats ? stats->projects : work.stats;
    const int index = row.GetCollectionIndex();
    const auto limit = row.GetMaxPlayerInstances();
    if (limit && completed.GetNumProjectsAdvanced(index) >= *limit) return false;

    const auto* extra = Definitions::GetProject_XP2Definitions().Find(row.GetTypeHash());
    if ((row.IsUnlocksFromEffect() || row.xp2_unlocks_from_effect || (extra && extra->IsUnlocksFromEffect())) &&
        !owner.GetSpecialAllowedProject(ProjectTypes{index})) return false;
    if (limit) {
        // The second cap counts only other cities' front orders, starting at zero.
        int queued = 0;
        for (const auto& [id, other] : world.players.at(city.GetOwner()).cities) {
            if (&other != &city && other.queue.GetCurrentProduction(Simulation::ProductionKind::project) == index)
                ++queued;
        }
        if (queued >= *limit) return false;
    }

    const auto& grants = world.grants;
    const auto* culture = owner.GetCulture();
    const auto* techs = owner.GetTechs();
    const auto reference = [](const auto* definition, int fallback) {
        return definition ? static_cast<int>(definition->GetCollectionIndex()) : fallback;
    };
    const int civic = reference(row.GetPrereqCivicReference(), row.civic);
    if (civic != -1) {
        const bool known = culture && grants.civics.GetCivicNode(civic)
            ? culture->HasCivic(grants.civics, civic)
            : work.has_civic && work.has_civic(civic);
        if (!known) return false;
    }
    const int tech = reference(row.GetPrereqTechReference(), row.technology);
    if (tech != -1) {
        const bool known = techs && grants.techs.GetTechNode(tech)
            ? techs->HasTech(grants.techs, tech)
            : work.has_tech && work.has_tech(tech);
        if (!known) return false;
    }
    const int district = reference(row.GetPrereqDistrictReference(), row.prerequisite_district);
    const auto* zoning = city.queue.effects.districts;
    if (district != -1 && (!zoning || zoning->GetNumDistrictsOfType(district, true, true) <= 0)) return false;
    const int building = reference(row.GetRequiredBuildingReference(), row.prerequisite_building);
    if (building != -1 && !city.buildings.HasBuilding(building)) return false;

    // Execute checks nonzero progress on each prerequisite, irrespective of
    // the minimum required later by CanAdvance.
    const auto& prerequisites = row.GetPrereqProjectCollectionReference().m_Items;
    if (prerequisites.empty()) {
        for (const auto& required : row.prerequisites)
            if (required.project != -1 && !completed.GetNumProjectsAdvanced(required.project)) return false;
    }
    for (const auto* required : prerequisites) {
        if (!required) continue;
        const auto* project = required->GetPrereqProjectReference();
        if (!project || !completed.GetNumProjectsAdvanced(project->GetCollectionIndex())) return false;
    }
    return true;
}

void evaluateUnits(CityPlotInfo& info, const City::Instance& city, const City::Placement& world,
                   const Simulation::CityYields& yields) {
    const auto& queue = city.queue;
    const auto* work = queue.effects.units;
    const auto& owner = world.grants.game.players.at(city.GetOwner());
    const auto* game = Context::Globals::GetGame();
    if (!work || !owner.military_ai || !owner.GetMilitaryAI().CanConstructUnits() ||
        !owner.grand_strategic_ai || !game || !game->global_ai || game->global_ai->m_valueHorizons.size() < 2) return;
    const auto discount = owner.GetGrandStrategicAI().GetPlayerDiscount();
    const int horizon = game->global_ai->GetHorizon(ValueHorizon::STANDARD);
    const auto research = [&](int tech, int civic) -> std::optional<int> {
        int science = 0, culture = 0;
        if (tech != -1) {
            if (!owner.research_ai || !owner.GetResearchAI().HasAnalysis(TechTypes{tech})) return std::nullopt;
            science = static_cast<int>(5u + owner.GetResearchAI().EstimatedTurnsToResearch(TechTypes{tech}));
        }
        if (civic != -1) {
            if (!owner.culture_ai || !owner.GetCultureAI().HasAnalysis(CivicTypes{civic})) return std::nullopt;
            culture = static_cast<int>(5u + owner.GetCultureAI().EstimatedTimeToResearch(CivicTypes{civic}));
        }
        return std::max(science, culture);
    };
    const auto current = queue.GetCurrentProduction(Simulation::ProductionKind::unit);
    for (const auto& row : Definitions::GetUnitDefinitions()) {
        const auto i = row->GetCollectionIndex();
        if (i >= work->definitions.size() || i >= work->player.entries.size() ||
            i >= queue.units_q8.size() || i >= queue.unit_modifiers.size()) continue;
        const auto& def = work->definitions[i];
        const int type = static_cast<int>(i);
        // Exclusion test for a single unit, ignoring prerequisites only here.
        if (def.hash != row->GetUnitTypeHash() || !queue.CanTrain(type, 0, false, false, true, true) ||
            (!row->GetPrereqBuildingCollection().GetCount() && !def.prerequisite_buildings.empty())) continue;
        const int tech = row->GetPrereqTechReference() ?
            static_cast<int>(row->GetPrereqTechReference()->GetCollectionIndex()) : def.technology;
        const int civic = row->GetPrereqCivicReference() ?
            static_cast<int>(row->GetPrereqCivicReference()->GetCollectionIndex()) : def.civic;
        const auto delay = research(tech, civic);
        if (!delay) continue;
        // GNU 0x1fd465c..0x1fd485d uses a signed minimum starting at zero.
        // An unlimited existing building immediately resets it and ends the search.
        int best = 0;
        bool resolved = true;
        for (const auto* required : row->GetPrereqBuildingCollection()) {
            if (!required) continue;
            const auto index = required->GetCollectionIndex();
            const auto& buildings = city.GetBuildings();
            if (buildings.HasBuilding(index)) {
                const int capacity = buildings.GetNumUnitsSupported(index);
                if (capacity < 0) {
                    best = 0;
                    break;
                }
                const auto* slots = work->great_works;
                if (!slots && queue.effects.buildings) slots = queue.effects.buildings->great_works;
                if (!work->creation) {
                    resolved = false;
                    break;
                }
                const auto count = work->GetNumUnitsFromCity(type, city.GetID());
                if (count < capacity && (!slots || &slots->buildings != &buildings)) {
                    resolved = false;
                    break;
                }
                if (count >= capacity || slots->GetFreeSlot(index) == -1)
                    best = std::min(best, -1);
                continue;
            }
            const auto* catalog = queue.effects.buildings;
            if (!Simulation::AICities::HasBuildingInputs(city, *required) || index >= queue.buildings_q8.size() ||
                (!queue.building_multipliers_q8.empty() && index >= queue.building_multipliers_q8.size())) {
                resolved = false;
                break;
            }
            const auto& building = catalog->definitions[index];
            const auto pending = research(required->GetPrereqTechReference() ?
                    int(required->GetPrereqTechReference()->GetCollectionIndex()) : building.technology,
                required->GetPrereqCivicReference() ?
                    int(required->GetPrereqCivicReference()->GetCollectionIndex()) : building.civic);
            if (!pending) {
                resolved = false;
                break;
            }
            const int turns = queue.GetTurnsLeft({Simulation::ProductionKind::building, int(index)}, building.rules,
                                                 yields.GetProductionYield(0xd8a30267u));
            const unsigned penalty = queue.GetCurrentProductionBuilding() == int(index) ? 0 : 10;
            best = std::min(best, static_cast<int>(unsigned(*pending) + turns + penalty));
        }
        if (!resolved) continue;
        int start = static_cast<int>(unsigned(*delay) + best);
        if (start < 0) continue;
        if (!row->IsMustPurchase()) {
            const int turns = queue.GetTurnsLeft({Simulation::ProductionKind::unit, type},
                {.cost = queue.GetUnitProductionCost(type, 0)}, yields.GetProductionYield(0x15d11e18u));
            const int delay = queue.IsEmpty() || current == type ? 0 : 10;
            start = static_cast<int>(static_cast<unsigned>(start) + turns + delay);
            if (start < 0) continue;
        }
        info.UnitPresentValue[i] = ValueManager::Value(UnitTypes{type}, discount, start, horizon, owner, city);
    }
}

void evaluateProjects(CityPlotInfo& info, const City::Instance& city, const City::Placement& world,
                      const Simulation::CityYields& yields) {
    auto* game = Context::Globals::GetGame();
    const auto& owner = world.grants.game.players.at(city.GetOwner());
    if (!owner.grand_strategic_ai || !game || !game->global_ai) return;
    const auto& global = game->GetGlobalAi();
    if (global.m_valueHorizons.size() < 2) return;
    const auto& strategy = owner.GetGrandStrategicAI();
    const auto discount = strategy.GetPlayerDiscount();
    const int horizon = global.GetHorizon(ValueHorizon::STANDARD);
    const auto& modifiers = global.GetProjectModifierAnalyzers();
    const auto& queue = city.queue;
    const auto& work = *queue.effects.projects;
    for (const auto& row : Definitions::GetProjectDefinitions()) {
        const auto index = row->GetCollectionIndex();
        if (index >= modifiers.size() || index >= work.definitions.size() ||
            index >= queue.projects_q8.size() || index >= queue.project_multipliers_q8.size()) continue;
        const auto& production = work.definitions[index];
        if ((row->IsOuterDefenseRepair() && !work.repair) ||
            production.GetProjectTypeHash() != row->GetProjectTypeHash() ||
            production.IsOuterDefenseRepair() != row->IsOuterDefenseRepair() ||
            !meetsProjectPrerequisites(*row, city, owner, world)) continue;
        const auto type = static_cast<ProjectTypes>(index);
        const auto turns = queue.GetTurnsLeft({Simulation::ProductionKind::project, static_cast<int>(index)},
                                              {}, yields.GetProductionYield());
        auto value = ValueManager::Value(type, discount, turns, horizon, owner, city, &modifiers[index]);
        if (value.raw != Simulation::AICities::invalid_value && strategy.IsProjectFavored(type))
            value.raw = static_cast<int>((std::int64_t{value.raw} * 384) >> 8);
        info.ProjectPresentValue[index] = value;
    }
}

void evaluateBuildings(CityPlotInfo& info, const City::Instance& city, const City::Placement& world,
                       const Simulation::CityYields& yields, bool evaluateWonders,
                       const Map::IInstance::Plot& site) {
    const auto& queue = city.queue;
    const auto* work = queue.effects.buildings;
    const auto* game = Context::Globals::GetGame();
    const auto& owner = world.grants.game.players.at(city.GetOwner());
    if (!work || !owner.grand_strategic_ai || !game || !game->global_ai ||
        game->global_ai->GetBuildingModifierAnalyzers().empty() || game->global_ai->m_valueHorizons.size() < 2) return;
    const auto discount = owner.GetGrandStrategicAI().GetPlayerDiscount();
    const int horizon = game->global_ai->GetHorizon(ValueHorizon::STANDARD);
    const auto researchTurns = [&](const Definition::Building& row) -> std::optional<int> {
        const auto i = row.GetCollectionIndex();
        if (i >= work->definitions.size() || i >= queue.buildings_q8.size() ||
            (!queue.building_multipliers_q8.empty() && i >= queue.building_multipliers_q8.size())) return std::nullopt;
        const auto& def = work->definitions[i];
        const int tech = row.GetPrereqTechReference() ?
            static_cast<int>(row.GetPrereqTechReference()->GetCollectionIndex()) : def.technology;
        const int civic = row.GetPrereqCivicReference() ?
            static_cast<int>(row.GetPrereqCivicReference()->GetCollectionIndex()) : def.civic;
        return prerequisiteTurns(owner, world.grants, tech, civic);
    };
    const auto duration = [&](int type) {
        return queue.GetTurnsLeft({Simulation::ProductionKind::building, type}, work->definitions[type].rules,
                                  yields.GetProductionYield(0xd8a30267u));
    };
    for (const auto& row : Definitions::GetBuildingDefinitions()) {
        const int type = row->GetCollectionIndex();
        if (row->IsIsWonder() && !evaluateWonders) continue;
        if (row->IsRequiresPlacement()) {
            if (!work->wonders || &work->wonders->city != &city ||
                !Simulation::AICities::HasBuildingInputs(city, *row)) continue;
            if (const int limit = row->GetMaxWorldInstances(); limit > 0) {
                const auto* registry = world.grants.game.components;
                const auto* stats = registry ? Game::Stats::Get(*registry) : nullptr;
                const auto* counts = stats ? &stats->buildings : work->definitions[type].completion->stats;
                if (!counts || counts->GetNumBuildings(type) >= limit) continue;
            }
            if (const int limit = row->GetMaxPlayerInstances(); limit > 0 &&
                (!work->player || work->player->GetNumBuildings(type) >= limit)) continue;

            const auto* adjacent = row->GetAdjacentDistrictReference();
            unsigned turns = 0;
            if (adjacent) {
                const auto* zoning = queue.effects.districts;
                const auto index = adjacent->GetCollectionIndex();
                if (!zoning) continue;
                if (!zoning->GetNumDistrictsOfType(index, false, true)) {
                    // GNU 0x1fd5351 compares allowed against existing, in that order.
                    if (adjacent->IsRequiresPopulation() && (!zoning->sites ||
                        zoning->GetNumAllowedDistricts(city.city, zoning->sites->world.population_per) >=
                            zoning->GetNumDistricts(true, false, true, false, false))) continue;
                    if (index >= queue.districts_q8.size() || index >= queue.district_multipliers_q8.size() ||
                        index >= zoning->Roster().costs.size()) continue;
                    turns += queue.GetTurnsLeft({Simulation::ProductionKind::district, int(index)}, {},
                                                 yields.GetProductionYield(0x080d3734u));
                    const auto* tech = adjacent->GetPrereqTechReference();
                    const auto* civic = adjacent->GetPrereqCivicReference();
                    const auto delay = prerequisiteTurns(owner, world.grants,
                        tech ? int(tech->GetCollectionIndex()) : -1, civic ? int(civic->GetCollectionIndex()) : -1);
                    if (!delay) continue;
                    turns += *delay;
                }
            }
            if (!work->wonders->world.CanHaveWonder(&site, type, city.GetOwner(),
                {true, true, true, !adjacent, false}, &city)) continue;
            const auto delay = researchTurns(*row);
            if (!delay) continue;
            turns += *delay;
            turns += duration(type);
            info.CanPlaceBuilding = true;
            if (int(turns) < 0 || game->global_ai->m_valueHorizons.size() < 3) continue;
            info.BuildingAdjacencyBonuses[type] = ValueManager::NetValue(BuildingTypes{type}, discount,
                int(turns), game->global_ai->GetHorizon(ValueHorizon::LONG), owner, city, site.GetLocation());
            continue;
        }
        if (site.GetLocation() != city.GetLocation() || !work->player || !work->player->CanEverConstruct(type) ||
            !Simulation::AICities::HasBuildingInputs(city, *row)) continue;
        const auto& def = work->definitions[type];
        // XP2 reads FullFailure (+1). Shortage and occupation can leave a
        // forecast even though GetBestBuilding will reject an immediate order.
        Simulation::ConstructionResults requirements;
        (void)queue.CanConstruct(type, requirements);
        if (requirements.blocked) continue;
        const auto research = researchTurns(*row);
        if (!research) continue;
        // XP2 adds in 32 bits and tests the sign only after the last prerequisite.
        unsigned turns = *research;
        const int district = row->GetPrereqDistrictReference() ?
            static_cast<int>(row->GetPrereqDistrictReference()->GetCollectionIndex()) : def.rules.prerequisite_district;
        if (district != -1) {
            const auto* zoning = queue.effects.districts;
            if (!zoning) continue;
            if (!zoning->GetNumDistrictsOfType(district, true, true)) {
                const auto i = static_cast<unsigned>(district);
                if (i >= queue.districts_q8.size() || i >= queue.district_multipliers_q8.size() ||
                    i >= zoning->Roster().costs.size()) continue;
                turns += queue.GetTurnsLeft({Simulation::ProductionKind::district, district}, {},
                                            yields.GetProductionYield(0x080d3734u));
                if (queue.GetCurrentProduction(Simulation::ProductionKind::district) != district) turns += 10;
            }
        }
        turns += duration(type);
        if (!queue.IsEmpty() && queue.GetCurrentProductionBuilding() != type) turns += 10;
        // Unlike CanConstruct, count every absent alternative in reference order.
        bool resolved = true;
        for (const auto* required : row->GetPrereqBuildingCollection()) {
            if (!required || city.buildings.HasBuilding(required->GetCollectionIndex())) continue;
            const auto delay = researchTurns(*required);
            if (!delay) {
                resolved = false;
                break;
            }
            turns += *delay;
            turns += duration(required->GetCollectionIndex());
        }
        const int start = static_cast<int>(turns);
        if (!resolved || start < 0) continue;
        info.BuildingAdjacencyBonuses[type] = ValueManager::NetValue(BuildingTypes{type}, discount, start,
                                                                    horizon, owner, city, PlotCoord::Default());
    }
}

} // namespace

// Linux XP2 RVA 0x1fd3c40
void CityPlotEvaluation::Execute(const uint32_t) {
    if (!m_plot.IsValid()) return;
    auto& info = m_evaluation;
    info.Location = m_plot;
    // Never reuse a previous bid on a blocked or unresolved path.
    const auto invalid = FixedPointT<8>::FromRaw(Simulation::AICities::invalid_value);
    const auto& districts = Definitions::GetDistrictDefinitions();
    const auto& improvements = Definitions::GetImprovementDefinitions();
    const auto& buildings = Definitions::GetBuildingDefinitions();
    std::fill_n(info.DistrictPresentValue, districts.GetCount(), invalid);
    std::fill_n(info.ImprovementPresentValue, improvements.GetCount(), invalid);
    std::fill_n(info.BuildingAdjacencyBonuses, buildings.GetCount(), invalid);
    if (info.UnitPresentValue)
        std::fill_n(info.UnitPresentValue, Definitions::GetUnitDefinitions().GetCount(), invalid);
    if (info.ProjectPresentValue)
        std::fill_n(info.ProjectPresentValue, Definitions::GetProjectDefinitions().GetCount(), invalid);
    auto& game = world->grants.game;
    const auto player = int(m_cityId.GetPlayer());
    if (!info.Revealed) {
        if (!game.visibility || !game.visibility->GetVisibility(player).IsRevealed(m_plot)) {
            Publish();
            return;
        }
        info.Revealed = true;
    }
    const auto& map = *world->grants.game.map;
    const auto* site = map.GetPlot(m_plot);
    const auto* city = game.map_instance
        ? City::CManager{*game.map_instance}.GetCity(City::CManager::Core::live, m_cityId)
        : Simulation::TeleportOperations::FindCity(world->players.at(player), m_cityId.GetID());
    if (!site || !city || city->GetComponentID() != m_cityId) {
        Publish();
        return;
    }
    const auto* builder = game.map_instance ? &game.map_instance->build : game.GetSignals().build;
    const auto* yields = builder ? &builder->yields : world->yield_rules;
    if (!yields && build && build->yields) yields = &build->yields->rules;
    if (!yields) throw std::logic_error("missing city plot yields");
    const auto& tile = yields->plots.at(site->index);
    info.Owned = tile.GetOwner() == player;
    info.Worked = world->IsBeingWorked(*site);
    info.Resource = ResourceTypes{yields->GetVisibleResource(player, tile.resource)};
    info.Feature = FeatureTypes{tile.feature};
    info.HasImprovement = tile.GetImprovementType() != -1;
    if (info.HasImprovement) info.HasPillagedImprovement = tile.IsImprovementPillaged();

    // With no owned neighbor XP2 leaves the previous purchase bit untouched.
    if (info.Owned) info.CanPurchase = false;
    else for (int direction = 0; direction < 6; ++direction) {
        const auto* next = map.GetAdjacentPlot(m_plot, direction);
        if (next && yields->plots.at(next->index).GetOwner() == player) {
            info.CanPurchase = true;
            break;
        }
    }
    if (tile.GetOwner() != -1 && Simulation::TeleportOperations::GetOwningCity(tile) != city->GetComponentID()) {
        info.CanPurchase = false;
        info.CanBuildDistrict = false;
        std::fill_n(info.DistrictPresentValue, districts.GetCount(), invalid);
        info.CanBuildImprovement = false;
        std::fill_n(info.ImprovementPresentValue, improvements.GetCount(), invalid);
        info.CanPlaceBuilding = false;
        std::fill_n(info.BuildingAdjacencyBonuses, buildings.GetCount(), invalid);
        Publish();
        return;
    }

    const bool district = tile.GetDistrictType() != -1;
    const auto* zoning = city->queue.effects.districts;
    const auto* placed = district && zoning ? zoning->GetDistrictAt(site->index) : nullptr;
    info.HasDistrict = placed && placed->IsComplete() && !placed->IsPillaged();
    if (info.HasDistrict || tile.impassable || tile.IsCanyon()) {
        if (info.CanBuildDistrict) std::fill_n(info.DistrictPresentValue, districts.GetCount(), invalid);
        info.CanBuildDistrict = false;
    } else {
        const auto& owner = game.players.at(player);
        const auto* planner = build ? build->GetCityPlanner() : nullptr;
        const auto* active = Context::Globals::GetGame();
        auto* terrain = game.map_instance ? &game.map_instance->GetTerrainBuilder() : world->terrain_builder;
        const auto* rates = build ? build->yields : nullptr;
        if (!rates && city->yields) rates = &*city->yields;
        for (const auto& row : districts) {
            const auto index = row->GetCollectionIndex();
            const int type = static_cast<int>(index);
            const auto* existing = row->IsOnePerCity() && zoning ? zoning->GetDistrict(type, false) : nullptr;
            const bool validFeature = city->queue.GetValidFeatureForDistrict(type, tile.feature);
            if ((existing && existing->plot != site->index) || row->IsInternalOnly() ||
                !owner.grand_strategic_ai || !planner || planner != &owner.GetGrandStrategicAI().GetCityPlanner() ||
                !planner->hasDistrictPreference(index) || planner->GetDistrictPreference(DistrictTypes{type}) == BuildingPreference{-1} ||
                !zoning || !zoning->Roster().CanEverZone(type)) continue;
            if (tile.GetDistrictType() != type && (!zoning->sites ||
                !zoning->sites->world.CanHaveDistrict(site, type, player, {true, true, true, validFeature}, city))) continue;
            info.CanBuildDistrict = true;
            if (!active || !active->global_ai || active->global_ai->m_valueHorizons.size() < 2 ||
                !terrain || &terrain->world.build != builder || !rates ||
                index >= city->queue.districts_q8.size() || index >= city->queue.district_multipliers_q8.size() ||
                index >= zoning->Roster().costs.size()) continue;
            const auto& resolved = zoning->Roster().definitions[index];
            const int tech = row->GetPrereqTechReference() ?
                static_cast<int>(row->GetPrereqTechReference()->GetCollectionIndex()) : resolved.technology;
            const int civic = row->GetPrereqCivicReference() ?
                static_cast<int>(row->GetPrereqCivicReference()->GetCollectionIndex()) : resolved.civic;
            const auto research = prerequisiteTurns(owner, world->grants, tech, civic);
            if (!research) continue;
            const int production = city->queue.GetTurnsLeft({Simulation::ProductionKind::district, type}, {},
                rates->GetProductionYield(0x080d3734u), 0, -1, site->index);
            const int turns = static_cast<int>(static_cast<unsigned>(production) + *research);
            if (turns < 0) continue;
            const Map::Plot::Instance plot{*terrain, *site};
            const auto discount = owner.GetGrandStrategicAI().GetPlayerDiscount();
            const int horizon = active->global_ai->GetHorizon(ValueHorizon::STANDARD);
            auto& value = info.DistrictPresentValue[index];
            value = ValueManager::NetValue(DistrictTypes{type}, discount, turns, horizon, &plot, *city);
            if (value != invalid && planner->GetDistrictPreference(DistrictTypes{type}) == BuildingPreference{1})
                value.SetRaw(static_cast<int>((std::int64_t{value.GetRaw()} * 384) >> 8));
        }
        info.NeighborCanHaveDistrict = false;
        for (int direction = 0; direction < 6; ++direction) {
            const auto* next = map.GetAdjacentPlot(m_plot, direction);
            if (!next || info.NeighborCanHaveDistrict) continue;
            const auto& neighbor = yields->plots.at(next->index);
            if (neighbor.GetDistrictType() != -1 || neighbor.IsCity(yields->defs) ||
                neighbor.impassable || neighbor.IsCanyon()) continue;
            if (neighbor.feature == -1 || Definitions::GetFeatureDefinitions().At(neighbor.feature)->IsRemovable())
                info.NeighborCanHaveDistrict = true;
        }
    }

    const bool center = tile.IsCity(yields->defs);
    info.CanBuildImprovement = false;
    if (!center && !district && tile.GetWonderType() == -1 && !tile.IsCanyon()) {
        if (!builder && improvements.GetCount()) throw std::logic_error("missing city improvement builder");
        for (const auto& row : improvements) {
            const int type = row->GetCollectionIndex();
            if (!builder->CanBuildImprovement(type, player, -1, true) ||
                !builder->CanHaveImprovement(*site, type, player, true)) {
                info.ImprovementPresentValue[type] = invalid;
                continue;
            }
            info.CanBuildImprovement = true;
            const auto* active = Context::Globals::GetGame();
            const auto& owner = game.players.at(player);
            auto* terrain = game.map_instance ? &game.map_instance->GetTerrainBuilder() : world->terrain_builder;
            if (!terrain || &terrain->world.build != builder || !owner.grand_strategic_ai ||
                !active || !active->global_ai || active->global_ai->m_valueHorizons.size() < 2) continue;
            // XP2 waits for the later of the technology and civic estimates.
            const auto& grants = world->grants;
            const auto& resolved = builder->definitions.at(type);
            const int tech = row->GetPrereqTechReference()
                ? static_cast<int>(row->GetPrereqTechReference()->GetCollectionIndex()) : resolved.tech;
            const int civic = row->GetPrereqCivicReference()
                ? static_cast<int>(row->GetPrereqCivicReference()->GetCollectionIndex()) : resolved.civic;
            const int start = prerequisiteTurns(owner, grants, tech, civic).value_or(-1);
            if (start < 0) continue;
            const Map::Plot::Instance plot{*terrain, *site};
            const auto discount = owner.GetGrandStrategicAI().GetPlayerDiscount();
            const int horizon = active->global_ai->GetHorizon(ValueHorizon::STANDARD);
            info.ImprovementPresentValue[type] = ValueManager::NetValue(ImprovementTypes{type}, discount,
                                                                       start, horizon, &plot, *city);
        }
    }

    if (center) {
        const auto* rates = build ? build->yields : nullptr;
        if (!rates && city->yields) rates = &*city->yields;
        if (rates && info.UnitPresentValue) evaluateUnits(info, *city, *world, *rates);
        if (rates && info.ProjectPresentValue && city->queue.effects.projects)
            evaluateProjects(info, *city, *world, *rates);
    }
    info.CanPlaceBuilding = false;
    if ((center || !district) && tile.GetWonderType() == -1 && !tile.IsCanyon()) {
        const auto* rates = build ? build->yields : nullptr;
        if (!rates && city->yields) rates = &*city->yields;
        if (rates) evaluateBuildings(info, *city, *world, *rates, m_evaluateWonders, *site);
    }
    Publish();
}

// Linux XP2 RVA 0x1fd58e0
CityPlotEvaluation::CityPlotEvaluation() : m_index(-1), m_plot(PlotCoord::Default()) {}

// Linux XP2 RVA 0x1fd5910
void CityPlotEvaluation::Initialize(const City::Instance* city, int plotIndex, int dataIndex,
    FixedPointT<8>* districtInfo, FixedPointT<8>* buildingInfo, FixedPointT<8>* improvementInfo,
    FixedPointT<8>* unitInfo, FixedPointT<8>* projectInfo, CityPlotReservationInfo* reservationInfo) {
    m_index = plotIndex;
    m_cityId = city->GetComponentID();
    data_index = dataIndex;
    world = build ? &build->manager().roster().player.world.cities : city->districts.world;
    if (!world) throw std::logic_error("missing city plot placement");
    if (auto* plot = Simulation::FoundCity::CityHexspace::GetPlotFromCityIndex(*world->grants.game.map, *city, plotIndex))
        m_evaluation.Location = m_plot = plot->GetLocation();
    const auto row = [dataIndex](FixedPointT<8>* values, unsigned count) {
        return count ? values + count * dataIndex : values;
    };
    m_evaluation.DistrictPresentValue = row(districtInfo, Definitions::GetDistrictDefinitions().GetCount());
    m_evaluation.BuildingAdjacencyBonuses = row(buildingInfo, Definitions::GetBuildingDefinitions().GetCount());
    m_evaluation.ImprovementPresentValue = row(improvementInfo, Definitions::GetImprovementDefinitions().GetCount());
    if (!plotIndex) {
        m_evaluation.UnitPresentValue = unitInfo;
        m_evaluation.ProjectPresentValue = projectInfo;
    }
    m_evaluation.Reservation = reservationInfo + dataIndex;
    const auto level = world->grants.game.GetConfiguration(city->GetOwner()).level;
    m_evaluateWonders = Definitions::GetCivilizationLevelDefinitions().Find(level)->IsCanBuildWonders();
}

// Linux XP2 RVA 0x1fd5a60
void CityPlotEvaluation::FindNeighbors(const Evaluators& evaluators) {
    if (!m_plot.IsValid()) return;
    int index = 0;
    world->grants.game.map->IterateNeighbors(m_evaluation.Location, 1,
        // Linux XP2 RVA 0x1fe0e90
        [&](const Map::IInstance::Plot* plot) {
            if (plot->GetLocation() == m_plot) return;
            const auto it = std::ranges::find_if(evaluators, [&](const auto& other) {
                return other.GetEvaluation().Location == plot->GetLocation();
            });
            m_evaluation.Neighbors[index++] = it == evaluators.end() ? -1 : static_cast<short>(it - evaluators.begin());
        });
}

// Linux XP2 RVA 0x1fd5b30
FixedPointT<8> CityPlotEvaluation::BestNetPresentValue(int, ImprovementTypes& bestImprovement, bool& needsClearing) const {
    bestImprovement = ImprovementTypes{-1};
    needsClearing = false;
    auto best = FixedPointT<8>::FromRaw(Simulation::AICities::invalid_value);
    if (!m_evaluation.CanBuildImprovement) return best;

    const auto count = Definitions::GetImprovementDefinitions().GetCount();
    for (unsigned i = 0; i < count; ++i) {
        const auto value = m_evaluation.ImprovementPresentValue[i];
        if (value.raw < 0 || value.raw <= best.raw) continue;
        bestImprovement = static_cast<ImprovementTypes>(i);
        best = value;
    }
    if (bestImprovement != ImprovementTypes{-1}) {
        auto& game = world->grants.game;
        const auto* builder = game.map_instance ? &game.map_instance->build : game.GetSignals().build;
        if (!builder) throw std::logic_error("missing city improvement builder");
        const auto& site = *game.map->GetPlot(m_plot);
        const auto owner = builder->yields.plots.at(site.index).GetOwner();
        needsClearing = !builder->CanHaveImprovement(site, static_cast<int>(bestImprovement), owner, false);
    }
    return best;
}

// Linux XP2 RVA 0x1fe5020
const CityPlotInfo& CityPlotEvaluation::GetEvaluation() const { return m_evaluation; }

// Linux XP2 RVA 0x1fe59a0
CityPlotReservationInfo& CityPlotEvaluation::GetReservation() { return *m_evaluation.Reservation; }

// Linux XP2 RVA 0x1ff8dd0
CityPlotEvaluation::CityPlotEvaluation(CityPlotEvaluation&&) = default;

// Linux XP2 RVA 0x1ffb6e0
CityPlotEvaluation::CityPlotEvaluation(const CityPlotEvaluation&) = default;

} // namespace GameCore::AI
