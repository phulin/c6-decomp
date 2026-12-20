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
        (!work.allowed || !work.allowed(index))) return false;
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
    const auto player = grants.players.find(city.GetOwner());
    const auto reference = [](const auto* definition, int fallback) {
        return definition ? static_cast<int>(definition->GetCollectionIndex()) : fallback;
    };
    const int civic = reference(row.GetPrereqCivicReference(), row.civic);
    if (civic != -1) {
        const bool known = player != grants.players.end() && grants.civics.GetCivicNode(civic)
            ? player->second.culture.HasCivic(grants.civics, civic)
            : work.has_civic && work.has_civic(civic);
        if (!known) return false;
    }
    const int tech = reference(row.GetPrereqTechReference(), row.technology);
    if (tech != -1) {
        const bool known = player != grants.players.end() && grants.techs.GetTechNode(tech)
            ? player->second.techs.HasTech(grants.techs, tech)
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
                       const Simulation::CityYields& yields, bool evaluateWonders) {
    const auto& queue = city.queue;
    const auto* work = queue.effects.buildings;
    const auto* game = Context::Globals::GetGame();
    const auto& owner = world.grants.game.players.at(city.GetOwner());
    if (!work || !work->player || !owner.grand_strategic_ai || !game || !game->global_ai ||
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
        if (row->IsRequiresPlacement() || !work->player->CanEverConstruct(type) ||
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
                    i >= zoning->player.costs.size()) continue;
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
    /* XP2 assembly
    0x1fd3c40: push   rbp
    0x1fd3c41: push   r15
    0x1fd3c43: push   r14
    0x1fd3c45: push   r13
    0x1fd3c47: push   r12
    0x1fd3c49: push   rbx
    0x1fd3c4a: sub    rsp,0x188
    0x1fd3c51: mov    r13,rdi
    0x1fd3c54: lea    r15,[r13+0x64]
    0x1fd3c58: mov    rdi,r15
    0x1fd3c5b: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x1fd3c60: test   al,al
    0x1fd3c62: je     1fd4ddc
    0x1fd3c68: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1fd3c6d: mov    rdi,rax
    0x1fd3c70: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1fd3c75: mov    rax,QWORD PTR [r13+0x64]
    0x1fd3c79: mov    QWORD PTR [r13+0x8],rax
    0x1fd3c7d: cmp    BYTE PTR [r13+0x59],0x0
    0x1fd3c82: jne    1fd3cac
    0x1fd3c84: lea    rdi,[r13+0x70]
    0x1fd3c88: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x1fd3c8d: mov    edi,eax
    0x1fd3c8f: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x1fd3c94: mov    rdi,rax
    0x1fd3c97: mov    rsi,r15
    0x1fd3c9a: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x1fd3c9f: test   al,al
    0x1fd3ca1: je     1fd4ddc
    0x1fd3ca7: mov    BYTE PTR [r13+0x59],0x1
    0x1fd3cac: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fd3cb1: mov    rdi,rax
    0x1fd3cb4: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x1fd3cb9: mov    rcx,QWORD PTR [rax]
    0x1fd3cbc: mov    QWORD PTR [rsp+0x30],rax
    0x1fd3cc1: mov    rdi,rax
    0x1fd3cc4: mov    rsi,r15
    0x1fd3cc7: call   QWORD PTR [rcx+0x78]
    0x1fd3cca: mov    r12,rax
    0x1fd3ccd: lea    r14,[r13+0x70]
    0x1fd3cd1: mov    rdi,r14
    0x1fd3cd4: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x1fd3cd9: mov    rbp,rax
    0x1fd3cdc: mov    rdi,rbp
    0x1fd3cdf: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x1fd3ce4: mov    rdi,rax
    0x1fd3ce7: call   1f06cf0 <GameCore::AI::CityBuild::GetCityPlanner() const@plt>
    0x1fd3cec: mov    QWORD PTR [rsp+0x38],rax
    0x1fd3cf1: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1fd3cf6: mov    QWORD PTR [rsp+0x60],rax
    0x1fd3cfb: mov    rdi,rbp
    0x1fd3cfe: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd3d03: mov    edi,eax
    0x1fd3d05: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fd3d0a: mov    QWORD PTR [rsp],rax
    0x1fd3d0e: mov    rdi,rax
    0x1fd3d11: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x1fd3d16: lea    rdi,[rsp+0x20]
    0x1fd3d1b: mov    rsi,rax
    0x1fd3d1e: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x1fd3d23: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fd3d28: mov    rdi,rax
    0x1fd3d2b: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fd3d30: mov    rbx,rax
    0x1fd3d33: mov    esi,0x1
    0x1fd3d38: mov    rdi,rbx
    0x1fd3d3b: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x1fd3d40: mov    DWORD PTR [rsp+0x44],eax
    0x1fd3d44: mov    esi,0x2
    0x1fd3d49: mov    QWORD PTR [rsp+0xb0],rbx
    0x1fd3d51: mov    rdi,rbx
    0x1fd3d54: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x1fd3d59: mov    DWORD PTR [rsp+0x94],eax
    0x1fd3d60: mov    rdi,r12
    0x1fd3d63: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x1fd3d68: mov    ebx,eax
    0x1fd3d6a: mov    rdi,r14
    0x1fd3d6d: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x1fd3d72: cmp    ebx,eax
    0x1fd3d74: sete   BYTE PTR [r13+0x5a]
    0x1fd3d79: mov    rdi,r12
    0x1fd3d7c: call   1fb4e20 <GameCore::Map::Plot::Instance::IsBeingWorked() const@plt>
    0x1fd3d81: mov    BYTE PTR [r13+0x5b],al
    0x1fd3d85: mov    rdi,r14
    0x1fd3d88: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x1fd3d8d: mov    edi,eax
    0x1fd3d8f: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fd3d94: mov    rdi,rax
    0x1fd3d97: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x1fd3d9c: mov    rbx,rax
    0x1fd3d9f: mov    rdi,r12
    0x1fd3da2: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x1fd3da7: mov    rdi,rbx
    0x1fd3daa: mov    esi,eax
    0x1fd3dac: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x1fd3db1: mov    DWORD PTR [r13+0x0],eax
    0x1fd3db5: mov    rdi,r12
    0x1fd3db8: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x1fd3dbd: mov    DWORD PTR [r13+0x4],eax
    0x1fd3dc1: mov    rdi,rbp
    0x1fd3dc4: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd3dc9: mov    rdi,rax
    0x1fd3dcc: call   1f89470 <GameCore::City::BuildQueue::IsEmpty() const@plt>
    0x1fd3dd1: mov    BYTE PTR [rsp+0x17],al
    0x1fd3dd5: mov    rdi,rbp
    0x1fd3dd8: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd3ddd: mov    rdi,rax
    0x1fd3de0: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x1fd3de5: mov    DWORD PTR [rsp+0x98],eax
    0x1fd3dec: mov    rdi,rbp
    0x1fd3def: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd3df4: mov    rdi,rax
    0x1fd3df7: call   1ee1de0 <GameCore::City::BuildQueue::GetCurrentProductionBuilding() const@plt>
    0x1fd3dfc: mov    DWORD PTR [rsp+0x58],eax
    0x1fd3e00: mov    QWORD PTR [rsp+0x8],rbp
    0x1fd3e05: mov    rdi,rbp
    0x1fd3e08: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd3e0d: mov    rdi,rax
    0x1fd3e10: call   1f9f840 <GameCore::City::BuildQueue::GetCurrentProductionDistrict() const@plt>
    0x1fd3e15: mov    rdi,r12
    0x1fd3e18: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x1fd3e1d: cmp    eax,0xffffffff
    0x1fd3e20: setne  BYTE PTR [r13+0x50]
    0x1fd3e25: je     1fd3e33
    0x1fd3e27: mov    rdi,r12
    0x1fd3e2a: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x1fd3e2f: mov    BYTE PTR [r13+0x52],al
    0x1fd3e33: xor    ebx,ebx
    0x1fd3e35: cmp    BYTE PTR [r13+0x5a],0x0
    0x1fd3e3a: je     1fd3e50
    0x1fd3e3c: mov    BYTE PTR [r13+0x57],bl
    0x1fd3e40: jmp    1fd3e86
    0x1fd3e42: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd3e50: mov    rdi,QWORD PTR [rsp+0x30]
    0x1fd3e55: mov    rsi,r15
    0x1fd3e58: mov    edx,ebx
    0x1fd3e5a: call   1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x1fd3e5f: test   rax,rax
    0x1fd3e62: je     1fd3e7e
    0x1fd3e64: mov    rdi,rax
    0x1fd3e67: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x1fd3e6c: mov    ebp,eax
    0x1fd3e6e: mov    rdi,r14
    0x1fd3e71: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x1fd3e76: cmp    ebp,eax
    0x1fd3e78: je     1fd40b3
    0x1fd3e7e: add    ebx,0x1
    0x1fd3e81: cmp    ebx,0x6
    0x1fd3e84: jb     1fd3e50
    0x1fd3e86: mov    rdi,r12
    0x1fd3e89: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x1fd3e8e: cmp    eax,0xffffffff
    0x1fd3e91: je     1fd3fbe
    0x1fd3e97: mov    rax,QWORD PTR [r12]
    0x1fd3e9b: mov    rdi,r12
    0x1fd3e9e: call   QWORD PTR [rax+0x38]
    0x1fd3ea1: lea    rbx,[rsp+0x118]
    0x1fd3ea9: mov    rdi,rbx
    0x1fd3eac: mov    rsi,rax
    0x1fd3eaf: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x1fd3eb4: lea    rbp,[rsp+0x120]
    0x1fd3ebc: mov    rdi,rbp
    0x1fd3ebf: mov    rsi,QWORD PTR [rsp+0x8]
    0x1fd3ec4: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x1fd3ec9: mov    rdi,rbx
    0x1fd3ecc: mov    rsi,rbp
    0x1fd3ecf: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x1fd3ed4: test   al,al
    0x1fd3ed6: je     1fd3fbe
    0x1fd3edc: mov    BYTE PTR [r13+0x57],0x0
    0x1fd3ee1: mov    BYTE PTR [r13+0x55],0x0
    0x1fd3ee6: mov    rbx,QWORD PTR [r13+0x20]
    0x1fd3eea: mov    rdi,QWORD PTR [rsp+0x60]
    0x1fd3eef: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x1fd3ef4: test   eax,eax
    0x1fd3ef6: je     1fd3f29
    0x1fd3ef8: mov    ebp,eax
    0x1fd3efa: add    rbp,0x1
    0x1fd3efe: mov    r14,QWORD PTR [rip+0x1b38483]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd3f05: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd3f10: mov    rdi,rbx
    0x1fd3f13: mov    rsi,r14
    0x1fd3f16: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd3f1b: add    rbx,0x4
    0x1fd3f1f: add    rbp,0xffffffffffffffff
    0x1fd3f23: cmp    rbp,0x1
    0x1fd3f27: jg     1fd3f10
    0x1fd3f29: mov    BYTE PTR [r13+0x54],0x0
    0x1fd3f2e: mov    rbx,QWORD PTR [r13+0x30]
    0x1fd3f32: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x1fd3f37: mov    rdi,rax
    0x1fd3f3a: call   1eb3c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::GetCount() const@plt>
    0x1fd3f3f: test   eax,eax
    0x1fd3f41: je     1fd3f69
    0x1fd3f43: mov    ebp,eax
    0x1fd3f45: add    rbp,0x1
    0x1fd3f49: mov    r14,QWORD PTR [rip+0x1b38438]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd3f50: mov    rdi,rbx
    0x1fd3f53: mov    rsi,r14
    0x1fd3f56: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd3f5b: add    rbx,0x4
    0x1fd3f5f: add    rbp,0xffffffffffffffff
    0x1fd3f63: cmp    rbp,0x1
    0x1fd3f67: jg     1fd3f50
    0x1fd3f69: mov    BYTE PTR [r13+0x56],0x0
    0x1fd3f6e: mov    rbx,QWORD PTR [r13+0x28]
    0x1fd3f72: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fd3f77: mov    rdi,rax
    0x1fd3f7a: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1fd3f7f: test   eax,eax
    0x1fd3f81: je     1fd4ddc
    0x1fd3f87: mov    ebp,eax
    0x1fd3f89: add    rbp,0x1
    0x1fd3f8d: mov    r14,QWORD PTR [rip+0x1b383f4]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd3f94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd3fa0: mov    rdi,rbx
    0x1fd3fa3: mov    rsi,r14
    0x1fd3fa6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd3fab: add    rbx,0x4
    0x1fd3faf: add    rbp,0xffffffffffffffff
    0x1fd3fb3: cmp    rbp,0x1
    0x1fd3fb7: jg     1fd3fa0
    0x1fd3fb9: jmp    1fd4ddc
    0x1fd3fbe: mov    rax,QWORD PTR [r12]
    0x1fd3fc2: mov    rdi,r12
    0x1fd3fc5: call   QWORD PTR [rax+0x38]
    0x1fd3fc8: mov    rdi,rax
    0x1fd3fcb: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x1fd3fd0: cmp    eax,0xffffffff
    0x1fd3fd3: mov    QWORD PTR [rsp+0x48],r13
    0x1fd3fd8: mov    QWORD PTR [rsp+0x18],r12
    0x1fd3fdd: mov    QWORD PTR [rsp+0xa8],r15
    0x1fd3fe5: mov    QWORD PTR [rsp+0xa0],r14
    0x1fd3fed: je     1fd404b
    0x1fd3fef: mov    rdi,QWORD PTR [rsp+0x8]
    0x1fd3ff4: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fd3ff9: mov    rbx,rax
    0x1fd3ffc: mov    rdi,r12
    0x1fd3fff: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x1fd4004: mov    rdi,rbx
    0x1fd4007: mov    esi,eax
    0x1fd4009: call   1e90040 <GameCore::City::Districts::GetDistrictAt(int) const@plt>
    0x1fd400e: mov    rdi,rax
    0x1fd4011: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x1fd4016: test   al,al
    0x1fd4018: je     1fd404b
    0x1fd401a: mov    rdi,QWORD PTR [rsp+0x8]
    0x1fd401f: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fd4024: mov    rbx,rax
    0x1fd4027: mov    rdi,r12
    0x1fd402a: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x1fd402f: mov    rdi,rbx
    0x1fd4032: mov    esi,eax
    0x1fd4034: call   1e90040 <GameCore::City::Districts::GetDistrictAt(int) const@plt>
    0x1fd4039: mov    rdi,rax
    0x1fd403c: call   1fb8d68 <GameCore::District::Instance::IsPillaged() const@plt>
    0x1fd4041: xor    al,0x1
    0x1fd4043: mov    BYTE PTR [r13+0x51],al
    0x1fd4047: je     1fd4050
    0x1fd4049: jmp    1fd4068
    0x1fd404b: mov    BYTE PTR [r13+0x51],0x0
    0x1fd4050: mov    rdi,r12
    0x1fd4053: call   1fb9140 <GameCore::Map::Plot::Instance::IsImpassable() const@plt>
    0x1fd4058: test   al,al
    0x1fd405a: jne    1fd4068
    0x1fd405c: mov    rdi,r12
    0x1fd405f: call   1fb8ec0 <GameCore::Map::Plot::Instance::IsCanyon() const@plt>
    0x1fd4064: test   al,al
    0x1fd4066: je     1fd40ba
    0x1fd4068: cmp    BYTE PTR [r13+0x55],0x0
    0x1fd406d: je     1fd40a9
    0x1fd406f: mov    rbx,QWORD PTR [r13+0x20]
    0x1fd4073: mov    rdi,QWORD PTR [rsp+0x60]
    0x1fd4078: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x1fd407d: test   eax,eax
    0x1fd407f: je     1fd40a9
    0x1fd4081: mov    ebp,eax
    0x1fd4083: add    rbp,0x1
    0x1fd4087: mov    r14,QWORD PTR [rip+0x1b382fa]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd408e: xchg   ax,ax
    0x1fd4090: mov    rdi,rbx
    0x1fd4093: mov    rsi,r14
    0x1fd4096: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd409b: add    rbx,0x4
    0x1fd409f: add    rbp,0xffffffffffffffff
    0x1fd40a3: cmp    rbp,0x1
    0x1fd40a7: jg     1fd4090
    0x1fd40a9: mov    BYTE PTR [r13+0x55],0x0
    0x1fd40ae: jmp    1fd44ac
    0x1fd40b3: mov    bl,0x1
    0x1fd40b5: jmp    1fd3e3c
    0x1fd40ba: mov    rbx,QWORD PTR [rsp+0x30]
    0x1fd40bf: mov    rdi,rbx
    0x1fd40c2: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x1fd40c7: mov    QWORD PTR [rsp+0x28],rax
    0x1fd40cc: mov    rdi,rbx
    0x1fd40cf: call   1f401c0 <GameCore::Map::Instance::GetImprovementYields() const@plt>
    0x1fd40d4: mov    rbx,QWORD PTR [rsp+0x60]
    0x1fd40d9: mov    rdi,rbx
    0x1fd40dc: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x1fd40e1: mov    rbp,rax
    0x1fd40e4: mov    rdi,rbx
    0x1fd40e7: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x1fd40ec: mov    r12,rax
    0x1fd40ef: cmp    rbp,r12
    0x1fd40f2: je     1fd43e4
    0x1fd40f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fd4100: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd4104: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x1fd4109: mov    r14d,eax
    0x1fd410c: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd4110: call   1f5fb10 <GameCore::Definition::District::IsOnePerCity() const@plt>
    0x1fd4115: mov    r15b,0x1
    0x1fd4118: test   al,al
    0x1fd411a: je     1fd4170
    0x1fd411c: mov    rbx,QWORD PTR [rsp+0x8]
    0x1fd4121: mov    rdi,rbx
    0x1fd4124: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fd4129: xor    edx,edx
    0x1fd412b: xor    ecx,ecx
    0x1fd412d: mov    rdi,rax
    0x1fd4130: mov    esi,r14d
    0x1fd4133: call   1fb9640 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    0x1fd4138: test   al,al
    0x1fd413a: je     1fd4175
    0x1fd413c: mov    rdi,rbx
    0x1fd413f: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fd4144: xor    edx,edx
    0x1fd4146: mov    rdi,rax
    0x1fd4149: mov    esi,r14d
    0x1fd414c: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x1fd4151: mov    rdi,rax
    0x1fd4154: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x1fd4159: cmp    rax,QWORD PTR [rsp+0x18]
    0x1fd415e: sete   r15b
    0x1fd4162: jmp    1fd4175
    0x1fd4164: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd4170: mov    rbx,QWORD PTR [rsp+0x8]
    0x1fd4175: mov    rdi,rbx
    0x1fd4178: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd417d: mov    rbx,rax
    0x1fd4180: mov    rdi,QWORD PTR [rsp+0x18]
    0x1fd4185: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x1fd418a: mov    rdi,rbx
    0x1fd418d: mov    esi,r14d
    0x1fd4190: mov    edx,eax
    0x1fd4192: call   1ef9680 <GameCore::City::BuildQueue::GetValidFeatureForDistrict(GameCore::DistrictTypes, GameCore::FeatureTypes) const@plt>
    0x1fd4197: mov    ebx,eax
    0x1fd4199: test   r15b,r15b
    0x1fd419c: je     1fd43c0
    0x1fd41a2: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd41a6: call   1f158b0 <GameCore::Definition::District::IsInternalOnly() const@plt>
    0x1fd41ab: test   al,al
    0x1fd41ad: jne    1fd43c0
    0x1fd41b3: mov    rdi,QWORD PTR [rsp+0x38]
    0x1fd41b8: mov    esi,r14d
    0x1fd41bb: call   1f8cd50 <GameCore::AI::CityPlanner::GetDistrictPreference(GameCore::DistrictTypes) const@plt>
    0x1fd41c0: cmp    eax,0xffffffff
    0x1fd41c3: je     1fd43c0
    0x1fd41c9: mov    rdi,QWORD PTR [rsp]
    0x1fd41cd: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x1fd41d2: mov    rdi,rax
    0x1fd41d5: mov    esi,r14d
    0x1fd41d8: call   1f79990 <GameCore::Player::Districts::CanEverZone(GameCore::DistrictTypes) const@plt>
    0x1fd41dd: test   al,al
    0x1fd41df: je     1fd43c0
    0x1fd41e5: mov    rdi,QWORD PTR [rsp+0x18]
    0x1fd41ea: mov    rax,QWORD PTR [rdi]
    0x1fd41ed: call   QWORD PTR [rax+0x38]
    0x1fd41f0: mov    rdi,rax
    0x1fd41f3: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x1fd41f8: cmp    eax,r14d
    0x1fd41fb: je     1fd4244
    0x1fd41fd: mov    rdi,QWORD PTR [rsp+0xa0]
    0x1fd4205: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x1fd420a: sub    rsp,0x8
    0x1fd420e: movzx  ebx,bl
    0x1fd4211: mov    r8d,0x1
    0x1fd4217: mov    r9d,0x1
    0x1fd421d: mov    rdi,QWORD PTR [rsp+0x30]
    0x1fd4222: mov    rsi,QWORD PTR [rsp+0x20]
    0x1fd4227: mov    edx,r14d
    0x1fd422a: mov    ecx,eax
    0x1fd422c: push   QWORD PTR [rsp+0x10]
    0x1fd4230: push   rbx
    0x1fd4231: push   0x1
    0x1fd4233: call   1faffe0 <GameCore::Map::Improvement::Builder::CanHaveDistrict(GameCore::Map::Plot::Instance const*, GameCore::DistrictTypes, GameCore::PlayerTypes, bool, bool, bool, bool, GameCore::City::Instance const*) const@plt>
    0x1fd4238: add    rsp,0x20
    0x1fd423c: test   al,al
    0x1fd423e: je     1fd43c0
    0x1fd4244: mov    BYTE PTR [r13+0x55],0x1
    0x1fd4249: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd424d: call   1ece760 <GameCore::Definition::District::GetPrereqTechReference() const@plt>
    0x1fd4252: xor    r15d,r15d
    0x1fd4255: mov    r13d,0x0
    0x1fd425b: test   rax,rax
    0x1fd425e: je     1fd428a
    0x1fd4260: mov    rdi,QWORD PTR [rsp]
    0x1fd4264: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x1fd4269: mov    rbx,rax
    0x1fd426c: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd4270: call   1ece760 <GameCore::Definition::District::GetPrereqTechReference() const@plt>
    0x1fd4275: mov    rdi,rax
    0x1fd4278: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x1fd427d: mov    rdi,rbx
    0x1fd4280: mov    esi,eax
    0x1fd4282: call   1f90c20 <GameCore::AI::Research::EstimatedTurnsToResearch(GameCore::TechTypes) const@plt>
    0x1fd4287: mov    r13d,eax
    0x1fd428a: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd428e: call   1f7ce30 <GameCore::Definition::District::GetPrereqCivicReference() const@plt>
    0x1fd4293: test   rax,rax
    0x1fd4296: je     1fd42c2
    0x1fd4298: mov    rdi,QWORD PTR [rsp]
    0x1fd429c: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x1fd42a1: mov    rbx,rax
    0x1fd42a4: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd42a8: call   1f7ce30 <GameCore::Definition::District::GetPrereqCivicReference() const@plt>
    0x1fd42ad: mov    rdi,rax
    0x1fd42b0: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x1fd42b5: mov    rdi,rbx
    0x1fd42b8: mov    esi,eax
    0x1fd42ba: call   1e856c0 <GameCore::AI::CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes) const@plt>
    0x1fd42bf: mov    r15d,eax
    0x1fd42c2: cmp    r13d,r15d
    0x1fd42c5: cmovge r15d,r13d
    0x1fd42c9: mov    rdi,QWORD PTR [rsp+0x8]
    0x1fd42ce: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd42d3: mov    rbx,rax
    0x1fd42d6: xor    esi,esi
    0x1fd42d8: lea    r13,[rsp+0x110]
    0x1fd42e0: mov    rdi,r13
    0x1fd42e3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd42e8: mov    edx,0xffffffff
    0x1fd42ed: mov    ecx,0xffffffff
    0x1fd42f2: mov    rdi,rbx
    0x1fd42f5: mov    esi,r14d
    0x1fd42f8: mov    r8,r13
    0x1fd42fb: mov    r13,QWORD PTR [rsp+0x18]
    0x1fd4300: mov    r9,r13
    0x1fd4303: call   1f4a9f0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::DistrictTypes, GameCore::FeatureTypes, GameCore::ResourceTypes, FixedPointT<8u>, GameCore::Map::Plot::Instance const*) const@plt>
    0x1fd4308: mov    ebx,eax
    0x1fd430a: add    ebx,r15d
    0x1fd430d: js     1fd43ad
    0x1fd4313: lea    r15,[rsp+0x108]
    0x1fd431b: mov    rdi,r15
    0x1fd431e: lea    rsi,[rsp+0x20]
    0x1fd4323: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fd4328: sub    rsp,0x8
    0x1fd432c: lea    rax,[rsp+0x128]
    0x1fd4334: mov    rdi,rax
    0x1fd4337: mov    esi,r14d
    0x1fd433a: mov    rdx,r15
    0x1fd433d: mov    ecx,ebx
    0x1fd433f: mov    r8d,DWORD PTR [rsp+0x4c]
    0x1fd4344: mov    r9,r13
    0x1fd4347: push   QWORD PTR [rsp+0x10]
    0x1fd434b: call   1ed7a40 <GameCore::AI::ValueManager::NetValue(GameCore::DistrictTypes, FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&)@plt>
    0x1fd4350: add    rsp,0x10
    0x1fd4354: mov    r13,QWORD PTR [rsp+0x48]
    0x1fd4359: mov    rax,QWORD PTR [r13+0x20]
    0x1fd435d: movsxd rbx,r14d
    0x1fd4360: lea    rdi,[rax+rbx*4]
    0x1fd4364: lea    rsi,[rsp+0x120]
    0x1fd436c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd4371: mov    rdi,QWORD PTR [rsp+0x38]
    0x1fd4376: mov    esi,r14d
    0x1fd4379: call   1f8cd50 <GameCore::AI::CityPlanner::GetDistrictPreference(GameCore::DistrictTypes) const@plt>
    0x1fd437e: cmp    eax,0x1
    0x1fd4381: jne    1fd43d7
    0x1fd4383: lea    r14,[rsp+0x120]
    0x1fd438b: mov    rdi,r14
    0x1fd438e: movss  xmm0,DWORD PTR [rip+0xe27fb2]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x1fd4396: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x1fd439b: mov    rax,QWORD PTR [r13+0x20]
    0x1fd439f: lea    rdi,[rax+rbx*4]
    0x1fd43a3: mov    rsi,r14
    0x1fd43a6: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x1fd43ab: jmp    1fd43d7
    0x1fd43ad: mov    r13,QWORD PTR [rsp+0x48]
    0x1fd43b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd43c0: mov    rax,QWORD PTR [r13+0x20]
    0x1fd43c4: movsxd rcx,r14d
    0x1fd43c7: lea    rdi,[rax+rcx*4]
    0x1fd43cb: mov    rsi,QWORD PTR [rip+0x1b37fb6]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd43d2: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd43d7: add    rbp,0x8
    0x1fd43db: cmp    r12,rbp
    0x1fd43de: jne    1fd4100
    0x1fd43e4: mov    BYTE PTR [r13+0x58],0x0
    0x1fd43e9: xor    ebx,ebx
    0x1fd43eb: mov    r15,QWORD PTR [rsp+0xa8]
    0x1fd43f3: mov    r12,QWORD PTR [rsp+0x18]
    0x1fd43f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fd4400: mov    rdi,QWORD PTR [rsp+0x30]
    0x1fd4405: mov    rsi,r15
    0x1fd4408: mov    edx,ebx
    0x1fd440a: call   1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x1fd440f: mov    rbp,rax
    0x1fd4412: test   rbp,rbp
    0x1fd4415: je     1fd44a0
    0x1fd441b: cmp    BYTE PTR [r13+0x58],0x0
    0x1fd4420: jne    1fd44a0
    0x1fd4426: mov    rax,QWORD PTR [rbp+0x0]
    0x1fd442a: mov    rdi,rbp
    0x1fd442d: call   QWORD PTR [rax+0x38]
    0x1fd4430: mov    rdi,rax
    0x1fd4433: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x1fd4438: cmp    eax,0xffffffff
    0x1fd443b: jne    1fd44a0
    0x1fd443d: mov    rdi,rbp
    0x1fd4440: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x1fd4445: test   al,al
    0x1fd4447: jne    1fd44a0
    0x1fd4449: mov    rdi,rbp
    0x1fd444c: call   1fb9140 <GameCore::Map::Plot::Instance::IsImpassable() const@plt>
    0x1fd4451: test   al,al
    0x1fd4453: jne    1fd44a0
    0x1fd4455: mov    rdi,rbp
    0x1fd4458: call   1fb8ec0 <GameCore::Map::Plot::Instance::IsCanyon() const@plt>
    0x1fd445d: test   al,al
    0x1fd445f: jne    1fd44a0
    0x1fd4461: mov    rdi,rbp
    0x1fd4464: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x1fd4469: cmp    eax,0xffffffff
    0x1fd446c: je     1fd4494
    0x1fd446e: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x1fd4473: mov    r14,rax
    0x1fd4476: mov    rdi,rbp
    0x1fd4479: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x1fd447e: mov    rdi,r14
    0x1fd4481: mov    esi,eax
    0x1fd4483: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x1fd4488: mov    rdi,rax
    0x1fd448b: call   1ef16d0 <GameCore::Definition::Feature::IsRemovable() const@plt>
    0x1fd4490: test   al,al
    0x1fd4492: je     1fd44a0
    0x1fd4494: mov    BYTE PTR [r13+0x58],0x1
    0x1fd4499: nop    DWORD PTR [rax+0x0]
    0x1fd44a0: add    ebx,0x1
    0x1fd44a3: cmp    ebx,0x6
    0x1fd44a6: jne    1fd4400
    0x1fd44ac: mov    rdi,r12
    0x1fd44af: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x1fd44b4: test   al,al
    0x1fd44b6: jne    1fd44f6
    0x1fd44b8: mov    rax,QWORD PTR [r12]
    0x1fd44bc: mov    rdi,r12
    0x1fd44bf: call   QWORD PTR [rax+0x38]
    0x1fd44c2: mov    rdi,rax
    0x1fd44c5: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x1fd44ca: cmp    eax,0xffffffff
    0x1fd44cd: jne    1fd44f6
    0x1fd44cf: mov    rax,QWORD PTR [r12]
    0x1fd44d3: mov    rdi,r12
    0x1fd44d6: call   QWORD PTR [rax+0x38]
    0x1fd44d9: mov    rdi,rax
    0x1fd44dc: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x1fd44e1: cmp    eax,0xffffffff
    0x1fd44e4: jne    1fd44f6
    0x1fd44e6: mov    rdi,r12
    0x1fd44e9: call   1fb8ec0 <GameCore::Map::Plot::Instance::IsCanyon() const@plt>
    0x1fd44ee: test   al,al
    0x1fd44f0: je     1fd56a0
    0x1fd44f6: mov    BYTE PTR [r13+0x54],0x0
    0x1fd44fb: mov    rbp,QWORD PTR [rsp+0x18]
    0x1fd4500: mov    rdi,rbp
    0x1fd4503: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x1fd4508: test   al,al
    0x1fd450a: je     1fd494f
    0x1fd4510: cmp    QWORD PTR [r13+0x40],0x0
    0x1fd4515: je     1fd494f
    0x1fd451b: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fd4520: mov    rbx,rax
    0x1fd4523: mov    rdi,QWORD PTR [rsp]
    0x1fd4527: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x1fd452c: mov    rdi,rax
    0x1fd452f: call   1fb9760 <GameCore::AI::Military::CanConstructUnits() const@plt>
    0x1fd4534: mov    r12d,eax
    0x1fd4537: mov    rdi,rbx
    0x1fd453a: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x1fd453f: mov    r15,rax
    0x1fd4542: mov    rdi,rbx
    0x1fd4545: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x1fd454a: mov    QWORD PTR [rsp+0xb8],rax
    0x1fd4552: cmp    r15,rax
    0x1fd4555: je     1fd494f
    0x1fd455b: mov    BYTE PTR [rsp+0x16],r12b
    0x1fd4560: mov    rdi,QWORD PTR [r15]
    0x1fd4563: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x1fd4568: mov    ecx,eax
    0x1fd456a: test   r12b,r12b
    0x1fd456d: je     1fd4830
    0x1fd4573: mov    rdi,QWORD PTR [rsp+0x8]
    0x1fd4578: mov    DWORD PTR [rsp+0x28],ecx
    0x1fd457c: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd4581: sub    rsp,0x8
    0x1fd4585: mov    edx,0x1
    0x1fd458a: mov    ecx,0x0
    0x1fd458f: xor    r8d,r8d
    0x1fd4592: mov    r9d,0x1
    0x1fd4598: mov    rdi,rax
    0x1fd459b: mov    esi,DWORD PTR [rsp+0x30]
    0x1fd459f: push   0x0
    0x1fd45a1: call   1e3b2a0 <GameCore::City::BuildQueue::CanTrain(GameCore::UnitTypes, bool, Data::TypedVariantMap*, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x1fd45a6: mov    ecx,DWORD PTR [rsp+0x38]
    0x1fd45aa: add    rsp,0x10
    0x1fd45ae: test   al,al
    0x1fd45b0: je     1fd4830
    0x1fd45b6: mov    rdi,QWORD PTR [r15]
    0x1fd45b9: call   1eef460 <GameCore::Definition::Unit::GetPrereqTechReference() const@plt>
    0x1fd45be: xor    ebp,ebp
    0x1fd45c0: mov    ebx,0x0
    0x1fd45c5: test   rax,rax
    0x1fd45c8: je     1fd45f5
    0x1fd45ca: mov    rdi,QWORD PTR [rsp]
    0x1fd45ce: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x1fd45d3: mov    rbx,rax
    0x1fd45d6: mov    rdi,QWORD PTR [r15]
    0x1fd45d9: call   1eef460 <GameCore::Definition::Unit::GetPrereqTechReference() const@plt>
    0x1fd45de: mov    rdi,rax
    0x1fd45e1: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x1fd45e6: mov    rdi,rbx
    0x1fd45e9: mov    esi,eax
    0x1fd45eb: call   1f90c20 <GameCore::AI::Research::EstimatedTurnsToResearch(GameCore::TechTypes) const@plt>
    0x1fd45f0: mov    ebx,eax
    0x1fd45f2: add    ebx,0x5
    0x1fd45f5: mov    rdi,QWORD PTR [r15]
    0x1fd45f8: call   1f49520 <GameCore::Definition::Unit::GetPrereqCivicReference() const@plt>
    0x1fd45fd: test   rax,rax
    0x1fd4600: je     1fd462d
    0x1fd4602: mov    rdi,QWORD PTR [rsp]
    0x1fd4606: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x1fd460b: mov    r14,rax
    0x1fd460e: mov    rdi,QWORD PTR [r15]
    0x1fd4611: call   1f49520 <GameCore::Definition::Unit::GetPrereqCivicReference() const@plt>
    0x1fd4616: mov    rdi,rax
    0x1fd4619: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x1fd461e: mov    rdi,r14
    0x1fd4621: mov    esi,eax
    0x1fd4623: call   1e856c0 <GameCore::AI::CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes) const@plt>
    0x1fd4628: mov    ebp,eax
    0x1fd462a: add    ebp,0x5
    0x1fd462d: cmp    ebx,ebp
    0x1fd462f: cmovge ebp,ebx
    0x1fd4632: mov    DWORD PTR [rsp+0x9c],ebp
    0x1fd4639: mov    rdi,QWORD PTR [r15]
    0x1fd463c: call   1e068b0 <GameCore::Definition::Unit::GetPrereqBuildingCollection() const@plt>
    0x1fd4641: mov    rbx,rax
    0x1fd4644: mov    rdi,rbx
    0x1fd4647: call   1f385e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::begin() const@plt>
    0x1fd464c: mov    r13,rax
    0x1fd464f: mov    rdi,rbx
    0x1fd4652: call   1fb3a90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::end() const@plt>
    0x1fd4657: mov    QWORD PTR [rsp+0x38],rax
    0x1fd465c: xor    r12d,r12d
    0x1fd465f: cmp    r13,rax
    0x1fd4662: je     1fd4850
    0x1fd4668: mov    QWORD PTR [rsp+0x68],r15
    0x1fd466d: nop    DWORD PTR [rax]
    0x1fd4670: mov    rdi,QWORD PTR [r13+0x0]
    0x1fd4674: test   rdi,rdi
    0x1fd4677: je     1fd481e
    0x1fd467d: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x1fd4682: mov    ebx,eax
    0x1fd4684: mov    rbp,QWORD PTR [rsp+0x8]
    0x1fd4689: mov    rdi,rbp
    0x1fd468c: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x1fd4691: mov    rdi,rax
    0x1fd4694: mov    esi,ebx
    0x1fd4696: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x1fd469b: test   al,al
    0x1fd469d: je     1fd4730
    0x1fd46a3: mov    rdi,rbp
    0x1fd46a6: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x1fd46ab: mov    rdi,rax
    0x1fd46ae: mov    esi,ebx
    0x1fd46b0: call   1f8b230 <GameCore::City::Buildings::GetNumUnitsSupported(GameCore::BuildingTypes) const@plt>
    0x1fd46b5: test   eax,eax
    0x1fd46b7: js     1fd484c
    0x1fd46bd: mov    rdi,QWORD PTR [rsp]
    0x1fd46c1: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x1fd46c6: mov    r14,rax
    0x1fd46c9: mov    rdi,rbp
    0x1fd46cc: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x1fd46d1: mov    rdi,r14
    0x1fd46d4: mov    esi,DWORD PTR [rsp+0x28]
    0x1fd46d8: mov    edx,eax
    0x1fd46da: call   1e560a0 <GameCore::Player::Units::GetNumUnitsFromCity(GameCore::UnitTypes, unsigned int) const@plt>
    0x1fd46df: mov    r14d,eax
    0x1fd46e2: mov    rdi,rbp
    0x1fd46e5: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x1fd46ea: mov    rdi,rax
    0x1fd46ed: mov    esi,ebx
    0x1fd46ef: call   1f8b230 <GameCore::City::Buildings::GetNumUnitsSupported(GameCore::BuildingTypes) const@plt>
    0x1fd46f4: cmp    r14d,eax
    0x1fd46f7: jge    1fd4718
    0x1fd46f9: mov    rdi,QWORD PTR [rsp+0x8]
    0x1fd46fe: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x1fd4703: mov    rdi,rax
    0x1fd4706: mov    esi,ebx
    0x1fd4708: call   1e7ff30 <GameCore::City::Buildings::GetFreeSlot(GameCore::BuildingTypes) const@plt>
    0x1fd470d: xor    ecx,ecx
    0x1fd470f: cmp    eax,0xffffffff
    0x1fd4712: jne    1fd4817
    0x1fd4718: mov    ecx,0xffffffff
    0x1fd471d: jmp    1fd4817
    0x1fd4722: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd4730: mov    rdi,QWORD PTR [r13+0x0]
    0x1fd4734: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x1fd4739: xor    ebx,ebx
    0x1fd473b: mov    r14d,0x0
    0x1fd4741: test   rax,rax
    0x1fd4744: je     1fd4774
    0x1fd4746: mov    rdi,QWORD PTR [rsp]
    0x1fd474a: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x1fd474f: mov    rbp,rax
    0x1fd4752: mov    rdi,QWORD PTR [r13+0x0]
    0x1fd4756: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x1fd475b: mov    rdi,rax
    0x1fd475e: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x1fd4763: mov    rdi,rbp
    0x1fd4766: mov    esi,eax
    0x1fd4768: call   1f90c20 <GameCore::AI::Research::EstimatedTurnsToResearch(GameCore::TechTypes) const@plt>
    0x1fd476d: mov    r14d,eax
    0x1fd4770: add    r14d,0x5
    0x1fd4774: mov    rdi,QWORD PTR [r13+0x0]
    0x1fd4778: call   1eaa870 <GameCore::Definition::Building::GetPrereqCivicReference() const@plt>
    0x1fd477d: test   rax,rax
    0x1fd4780: je     1fd47ae
    0x1fd4782: mov    rdi,QWORD PTR [rsp]
    0x1fd4786: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x1fd478b: mov    rbx,rax
    0x1fd478e: mov    rdi,QWORD PTR [r13+0x0]
    0x1fd4792: call   1eaa870 <GameCore::Definition::Building::GetPrereqCivicReference() const@plt>
    0x1fd4797: mov    rdi,rax
    0x1fd479a: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x1fd479f: mov    rdi,rbx
    0x1fd47a2: mov    esi,eax
    0x1fd47a4: call   1e856c0 <GameCore::AI::CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes) const@plt>
    0x1fd47a9: mov    ebx,eax
    0x1fd47ab: add    ebx,0x5
    0x1fd47ae: cmp    r14d,ebx
    0x1fd47b1: cmovge ebx,r14d
    0x1fd47b5: mov    rdi,QWORD PTR [rsp+0x8]
    0x1fd47ba: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd47bf: mov    r14,rax
    0x1fd47c2: mov    rdi,QWORD PTR [r13+0x0]
    0x1fd47c6: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x1fd47cb: mov    ebp,eax
    0x1fd47cd: xor    esi,esi
    0x1fd47cf: lea    r15,[rsp+0x100]
    0x1fd47d7: mov    rdi,r15
    0x1fd47da: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd47df: mov    ecx,0xffffffff
    0x1fd47e4: mov    r8d,0xffffffff
    0x1fd47ea: mov    rdi,r14
    0x1fd47ed: mov    esi,ebp
    0x1fd47ef: mov    rdx,r15
    0x1fd47f2: call   1e316c0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::BuildingTypes, FixedPointT<8u>, GameCore::FeatureTypes, GameCore::ResourceTypes) const@plt>
    0x1fd47f7: mov    ebp,eax
    0x1fd47f9: lea    r14d,[rbx+rbp*1]
    0x1fd47fd: mov    rdi,QWORD PTR [r13+0x0]
    0x1fd4801: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x1fd4806: cmp    DWORD PTR [rsp+0x58],eax
    0x1fd480a: lea    ecx,[rbp+rbx*1+0xa]
    0x1fd480e: cmove  ecx,r14d
    0x1fd4812: mov    r15,QWORD PTR [rsp+0x68]
    0x1fd4817: cmp    ecx,r12d
    0x1fd481a: cmovle r12d,ecx
    0x1fd481e: add    r13,0x8
    0x1fd4822: cmp    QWORD PTR [rsp+0x38],r13
    0x1fd4827: jne    1fd4670
    0x1fd482d: jmp    1fd4850
    0x1fd482f: nop
    0x1fd4830: mov    rax,QWORD PTR [r13+0x40]
    0x1fd4834: movsxd rcx,ecx
    0x1fd4837: lea    rdi,[rax+rcx*4]
    0x1fd483b: mov    rsi,QWORD PTR [rip+0x1b37b46]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd4842: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd4847: jmp    1fd493d
    0x1fd484c: xor    r12d,r12d
    0x1fd484f: nop
    0x1fd4850: add    r12d,DWORD PTR [rsp+0x9c]
    0x1fd4858: mov    r13,QWORD PTR [rsp+0x48]
    0x1fd485d: js     1fd491a
    0x1fd4863: mov    rdi,QWORD PTR [r15]
    0x1fd4866: call   1eed5a0 <GameCore::Definition::Unit::IsMustPurchase() const@plt>
    0x1fd486b: test   al,al
    0x1fd486d: jne    1fd48c3
    0x1fd486f: mov    rdi,QWORD PTR [rsp+0x8]
    0x1fd4874: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd4879: mov    rbx,rax
    0x1fd487c: xor    esi,esi
    0x1fd487e: lea    rbp,[rsp+0xf8]
    0x1fd4886: mov    rdi,rbp
    0x1fd4889: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd488e: xor    edx,edx
    0x1fd4890: mov    rdi,rbx
    0x1fd4893: mov    ebx,DWORD PTR [rsp+0x28]
    0x1fd4897: mov    esi,ebx
    0x1fd4899: mov    rcx,rbp
    0x1fd489c: call   1e45b00 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::UnitTypes, GameCore::MilitaryFormationTypes, FixedPointT<8u>) const@plt>
    0x1fd48a1: lea    ecx,[rax+r12*1]
    0x1fd48a5: cmp    DWORD PTR [rsp+0x98],ebx
    0x1fd48ac: lea    r12d,[rax+r12*1+0xa]
    0x1fd48b1: cmove  r12d,ecx
    0x1fd48b5: cmp    BYTE PTR [rsp+0x17],0x0
    0x1fd48ba: cmovne r12d,ecx
    0x1fd48be: test   r12d,r12d
    0x1fd48c1: js     1fd491a
    0x1fd48c3: lea    rbx,[rsp+0xf0]
    0x1fd48cb: mov    rdi,rbx
    0x1fd48ce: lea    rsi,[rsp+0x20]
    0x1fd48d3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fd48d8: sub    rsp,0x8
    0x1fd48dc: lea    r14,[rsp+0x128]
    0x1fd48e4: mov    rdi,r14
    0x1fd48e7: mov    ebp,DWORD PTR [rsp+0x30]
    0x1fd48eb: mov    esi,ebp
    0x1fd48ed: mov    rdx,rbx
    0x1fd48f0: mov    ecx,r12d
    0x1fd48f3: mov    r8d,DWORD PTR [rsp+0x4c]
    0x1fd48f8: mov    r9,QWORD PTR [rsp+0x8]
    0x1fd48fd: push   QWORD PTR [rsp+0x10]
    0x1fd4901: call   1e8edf0 <GameCore::AI::ValueManager::Value(GameCore::UnitTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&)@plt>
    0x1fd4906: add    rsp,0x10
    0x1fd490a: mov    rax,QWORD PTR [r13+0x40]
    0x1fd490e: movsxd rcx,ebp
    0x1fd4911: lea    rdi,[rax+rcx*4]
    0x1fd4915: mov    rsi,r14
    0x1fd4918: jmp    1fd492e
    0x1fd491a: mov    rax,QWORD PTR [r13+0x40]
    0x1fd491e: movsxd rcx,DWORD PTR [rsp+0x28]
    0x1fd4923: lea    rdi,[rax+rcx*4]
    0x1fd4927: mov    rsi,QWORD PTR [rip+0x1b37a5a]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd492e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd4933: mov    rbp,QWORD PTR [rsp+0x18]
    0x1fd4938: mov    r12b,BYTE PTR [rsp+0x16]
    0x1fd493d: add    r15,0x8
    0x1fd4941: cmp    r15,QWORD PTR [rsp+0xb8]
    0x1fd4949: jne    1fd4560
    0x1fd494f: mov    rdi,rbp
    0x1fd4952: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x1fd4957: test   al,al
    0x1fd4959: mov    r15,QWORD PTR [rsp+0x8]
    0x1fd495e: je     1fd4d8e
    0x1fd4964: cmp    QWORD PTR [r13+0x38],0x0
    0x1fd4969: je     1fd4d8e
    0x1fd496f: mov    rdi,QWORD PTR [rsp+0xb0]
    0x1fd4977: call   1f7d620 <GameCore::AI::GlobalAi::GetProjectModifierAnalyzers() const@plt>
    0x1fd497c: mov    QWORD PTR [rsp+0x28],rax
    0x1fd4981: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x1fd4986: mov    rbx,rax
    0x1fd4989: mov    rdi,rbx
    0x1fd498c: call   1e14930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin() const@plt>
    0x1fd4991: mov    r14,rax
    0x1fd4994: mov    rdi,rbx
    0x1fd4997: call   1e2c7e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end() const@plt>
    0x1fd499c: mov    QWORD PTR [rsp+0x38],rax
    0x1fd49a1: cmp    r14,rax
    0x1fd49a4: je     1fd4d8e
    0x1fd49aa: lea    r12,[rsp+0x120]
    0x1fd49b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd49c0: mov    rdi,QWORD PTR [r14]
    0x1fd49c3: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x1fd49c8: mov    r13d,eax
    0x1fd49cb: mov    rsi,QWORD PTR [r14]
    0x1fd49ce: mov    rdi,r12
    0x1fd49d1: call   1e73150 <GameCore::Definition::Project::GetMaxPlayerInstances() const@plt>
    0x1fd49d6: mov    rdi,r12
    0x1fd49d9: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x1fd49de: test   al,al
    0x1fd49e0: je     1fd4a18
    0x1fd49e2: mov    rdi,QWORD PTR [rsp]
    0x1fd49e6: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x1fd49eb: mov    rdi,rax
    0x1fd49ee: mov    esi,r13d
    0x1fd49f1: call   1f46820 <GameCore::Player::Stats::GetNumProjectsAdvanced(GameCore::ProjectTypes) const@plt>
    0x1fd49f6: mov    ebx,eax
    0x1fd49f8: mov    rsi,QWORD PTR [r14]
    0x1fd49fb: lea    rbp,[rsp+0x50]
    0x1fd4a00: mov    rdi,rbp
    0x1fd4a03: call   1e73150 <GameCore::Definition::Project::GetMaxPlayerInstances() const@plt>
    0x1fd4a08: mov    rdi,rbp
    0x1fd4a0b: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x1fd4a10: cmp    ebx,DWORD PTR [rax]
    0x1fd4a12: jge    1fd4d60
    0x1fd4a18: call   1f15dc0 <GameCore::Definitions::GetProject_XP2Definitions()@plt>
    0x1fd4a1d: mov    rbx,rax
    0x1fd4a20: mov    rdi,QWORD PTR [r14]
    0x1fd4a23: call   1e24ad0 <GameCore::Definition::Project::GetTypeHash() const@plt>
    0x1fd4a28: mov    rdi,rbx
    0x1fd4a2b: mov    esi,eax
    0x1fd4a2d: call   1f7f9c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::Find(unsigned int) const@plt>
    0x1fd4a32: mov    rbp,rax
    0x1fd4a35: mov    rdi,QWORD PTR [r14]
    0x1fd4a38: call   1dff780 <GameCore::Definition::Project::IsUnlocksFromEffect() const@plt>
    0x1fd4a3d: test   al,al
    0x1fd4a3f: jne    1fd4a54
    0x1fd4a41: mov    bl,0x1
    0x1fd4a43: test   rbp,rbp
    0x1fd4a46: je     1fd4a62
    0x1fd4a48: mov    rdi,rbp
    0x1fd4a4b: call   1e360c0 <GameCore::Definition::Project_XP2::IsUnlocksFromEffect() const@plt>
    0x1fd4a50: test   al,al
    0x1fd4a52: je     1fd4a62
    0x1fd4a54: mov    rdi,QWORD PTR [rsp]
    0x1fd4a58: mov    esi,r13d
    0x1fd4a5b: call   1f3a450 <GameCore::Player::Instance::GetSpecialAllowedProject(GameCore::ProjectTypes) const@plt>
    0x1fd4a60: mov    ebx,eax
    0x1fd4a62: mov    rsi,QWORD PTR [r14]
    0x1fd4a65: mov    rdi,r12
    0x1fd4a68: call   1e73150 <GameCore::Definition::Project::GetMaxPlayerInstances() const@plt>
    0x1fd4a6d: mov    rdi,r12
    0x1fd4a70: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x1fd4a75: test   al,al
    0x1fd4a77: je     1fd4b19
    0x1fd4a7d: mov    rdi,QWORD PTR [rsp]
    0x1fd4a81: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fd4a86: mov    rbp,rax
    0x1fd4a89: mov    rdi,rbp
    0x1fd4a8c: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x1fd4a91: mov    QWORD PTR [rsp+0x120],rax
    0x1fd4a99: mov    rdi,rbp
    0x1fd4a9c: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x1fd4aa1: mov    QWORD PTR [rsp+0x50],rax
    0x1fd4aa6: mov    rdi,r12
    0x1fd4aa9: lea    rsi,[rsp+0x50]
    0x1fd4aae: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fd4ab3: xor    ebp,ebp
    0x1fd4ab5: test   al,al
    0x1fd4ab7: je     1fd4b00
    0x1fd4ab9: xor    ebp,ebp
    0x1fd4abb: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fd4ac0: mov    rdi,r12
    0x1fd4ac3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x1fd4ac8: cmp    rax,r15
    0x1fd4acb: je     1fd4ae7
    0x1fd4acd: mov    rdi,rax
    0x1fd4ad0: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd4ad5: mov    rdi,rax
    0x1fd4ad8: call   1edc7c0 <GameCore::City::BuildQueue::GetCurrentProductionProject() const@plt>
    0x1fd4add: xor    ecx,ecx
    0x1fd4adf: cmp    eax,r13d
    0x1fd4ae2: sete   cl
    0x1fd4ae5: add    ebp,ecx
    0x1fd4ae7: mov    rdi,r12
    0x1fd4aea: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x1fd4aef: mov    rdi,r12
    0x1fd4af2: lea    rsi,[rsp+0x50]
    0x1fd4af7: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fd4afc: test   al,al
    0x1fd4afe: jne    1fd4ac0
    0x1fd4b00: mov    rsi,QWORD PTR [r14]
    0x1fd4b03: mov    rdi,r12
    0x1fd4b06: call   1e73150 <GameCore::Definition::Project::GetMaxPlayerInstances() const@plt>
    0x1fd4b0b: mov    rdi,r12
    0x1fd4b0e: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x1fd4b13: cmp    ebp,DWORD PTR [rax]
    0x1fd4b15: jl     1fd4b19
    0x1fd4b17: xor    ebx,ebx
    0x1fd4b19: test   bl,bl
    0x1fd4b1b: je     1fd4d60
    0x1fd4b21: mov    rdi,QWORD PTR [r14]
    0x1fd4b24: call   1e000b0 <GameCore::Definition::Project::GetPrereqCivicReference() const@plt>
    0x1fd4b29: test   rax,rax
    0x1fd4b2c: je     1fd4b5c
    0x1fd4b2e: mov    rdi,QWORD PTR [rsp]
    0x1fd4b32: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x1fd4b37: mov    rbx,rax
    0x1fd4b3a: mov    rdi,QWORD PTR [r14]
    0x1fd4b3d: call   1e000b0 <GameCore::Definition::Project::GetPrereqCivicReference() const@plt>
    0x1fd4b42: mov    rdi,rax
    0x1fd4b45: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x1fd4b4a: mov    rdi,rbx
    0x1fd4b4d: mov    esi,eax
    0x1fd4b4f: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x1fd4b54: test   al,al
    0x1fd4b56: je     1fd4d60
    0x1fd4b5c: mov    rdi,QWORD PTR [r14]
    0x1fd4b5f: call   1e52900 <GameCore::Definition::Project::GetPrereqTechReference() const@plt>
    0x1fd4b64: test   rax,rax
    0x1fd4b67: je     1fd4b97
    0x1fd4b69: mov    rdi,QWORD PTR [rsp]
    0x1fd4b6d: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x1fd4b72: mov    rbx,rax
    0x1fd4b75: mov    rdi,QWORD PTR [r14]
    0x1fd4b78: call   1e52900 <GameCore::Definition::Project::GetPrereqTechReference() const@plt>
    0x1fd4b7d: mov    rdi,rax
    0x1fd4b80: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x1fd4b85: mov    rdi,rbx
    0x1fd4b88: mov    esi,eax
    0x1fd4b8a: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x1fd4b8f: test   al,al
    0x1fd4b91: je     1fd4d60
    0x1fd4b97: mov    rdi,QWORD PTR [r14]
    0x1fd4b9a: call   1e542b0 <GameCore::Definition::Project::GetPrereqDistrictReference() const@plt>
    0x1fd4b9f: test   rax,rax
    0x1fd4ba2: je     1fd4bdb
    0x1fd4ba4: mov    rdi,r15
    0x1fd4ba7: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fd4bac: mov    rbx,rax
    0x1fd4baf: mov    rdi,QWORD PTR [r14]
    0x1fd4bb2: call   1e542b0 <GameCore::Definition::Project::GetPrereqDistrictReference() const@plt>
    0x1fd4bb7: mov    rdi,rax
    0x1fd4bba: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x1fd4bbf: mov    edx,0x1
    0x1fd4bc4: mov    ecx,0x1
    0x1fd4bc9: mov    rdi,rbx
    0x1fd4bcc: mov    esi,eax
    0x1fd4bce: call   1fb9148 <GameCore::City::Districts::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool) const@plt>
    0x1fd4bd3: test   eax,eax
    0x1fd4bd5: jle    1fd4d60
    0x1fd4bdb: mov    rdi,QWORD PTR [r14]
    0x1fd4bde: call   1edcf60 <GameCore::Definition::Project::GetRequiredBuildingReference() const@plt>
    0x1fd4be3: test   rax,rax
    0x1fd4be6: je     1fd4c15
    0x1fd4be8: mov    rdi,r15
    0x1fd4beb: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x1fd4bf0: mov    rbx,rax
    0x1fd4bf3: mov    rdi,QWORD PTR [r14]
    0x1fd4bf6: call   1edcf60 <GameCore::Definition::Project::GetRequiredBuildingReference() const@plt>
    0x1fd4bfb: mov    rdi,rax
    0x1fd4bfe: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x1fd4c03: mov    rdi,rbx
    0x1fd4c06: mov    esi,eax
    0x1fd4c08: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x1fd4c0d: test   al,al
    0x1fd4c0f: je     1fd4d60
    0x1fd4c15: mov    rdi,QWORD PTR [r14]
    0x1fd4c18: call   1ef5bf0 <GameCore::Definition::Project::GetPrereqProjectCollectionReference() const@plt>
    0x1fd4c1d: mov    rbp,rax
    0x1fd4c20: mov    rdi,rbp
    0x1fd4c23: call   1efbd90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::begin() const@plt>
    0x1fd4c28: mov    rbx,rax
    0x1fd4c2b: mov    rdi,rbp
    0x1fd4c2e: call   1eb7e40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::end() const@plt>
    0x1fd4c33: mov    rbp,rax
    0x1fd4c36: cmp    rbx,rbp
    0x1fd4c39: je     1fd4c82
    0x1fd4c3b: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fd4c40: cmp    QWORD PTR [rbx],0x0
    0x1fd4c44: je     1fd4c79
    0x1fd4c46: mov    rdi,QWORD PTR [rsp]
    0x1fd4c4a: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x1fd4c4f: mov    r15,rax
    0x1fd4c52: mov    rdi,QWORD PTR [rbx]
    0x1fd4c55: call   1e66a60 <GameCore::Definition::ProjectPrereq::GetPrereqProjectReference() const@plt>
    0x1fd4c5a: mov    rdi,rax
    0x1fd4c5d: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x1fd4c62: mov    rdi,r15
    0x1fd4c65: mov    r15,QWORD PTR [rsp+0x8]
    0x1fd4c6a: mov    esi,eax
    0x1fd4c6c: call   1f46820 <GameCore::Player::Stats::GetNumProjectsAdvanced(GameCore::ProjectTypes) const@plt>
    0x1fd4c71: test   eax,eax
    0x1fd4c73: je     1fd4d60
    0x1fd4c79: add    rbx,0x8
    0x1fd4c7d: cmp    rbp,rbx
    0x1fd4c80: jne    1fd4c40
    0x1fd4c82: mov    rdi,r15
    0x1fd4c85: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd4c8a: mov    rbx,rax
    0x1fd4c8d: xor    esi,esi
    0x1fd4c8f: lea    rbp,[rsp+0xe8]
    0x1fd4c97: mov    rdi,rbp
    0x1fd4c9a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd4c9f: mov    rdi,rbx
    0x1fd4ca2: mov    esi,r13d
    0x1fd4ca5: mov    rdx,rbp
    0x1fd4ca8: call   1f8fad0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::ProjectTypes, FixedPointT<8u>) const@plt>
    0x1fd4cad: mov    ebp,eax
    0x1fd4caf: lea    rbx,[rsp+0x88]
    0x1fd4cb7: mov    rdi,rbx
    0x1fd4cba: lea    rsi,[rsp+0x20]
    0x1fd4cbf: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fd4cc4: movsxd rbx,r13d
    0x1fd4cc7: mov    rdi,QWORD PTR [rsp+0x28]
    0x1fd4ccc: mov    rsi,rbx
    0x1fd4ccf: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fd4cd4: mov    rdi,r12
    0x1fd4cd7: mov    esi,r13d
    0x1fd4cda: lea    rdx,[rsp+0x88]
    0x1fd4ce2: mov    ecx,ebp
    0x1fd4ce4: mov    r8d,DWORD PTR [rsp+0x44]
    0x1fd4ce9: mov    r9,QWORD PTR [rsp]
    0x1fd4ced: push   rax
    0x1fd4cee: push   r15
    0x1fd4cf0: call   1e58480 <GameCore::AI::ValueManager::Value(GameCore::ProjectTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x1fd4cf5: add    rsp,0x10
    0x1fd4cf9: mov    rbp,QWORD PTR [rsp+0x48]
    0x1fd4cfe: mov    rax,QWORD PTR [rbp+0x38]
    0x1fd4d02: mov    QWORD PTR [rsp+0x58],rbx
    0x1fd4d07: lea    rdi,[rax+rbx*4]
    0x1fd4d0b: mov    rsi,r12
    0x1fd4d0e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd4d13: mov    rdi,QWORD PTR [rsp]
    0x1fd4d17: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x1fd4d1c: mov    rdi,rax
    0x1fd4d1f: mov    esi,r13d
    0x1fd4d22: mov    r13,rbp
    0x1fd4d25: call   1f8a790 <GameCore::AI::GrandStrategic::IsProjectFavored(GameCore::ProjectTypes) const@plt>
    0x1fd4d2a: test   al,al
    0x1fd4d2c: je     1fd4d7f
    0x1fd4d2e: mov    rdi,r12
    0x1fd4d31: movss  xmm0,DWORD PTR [rip+0xe2760f]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x1fd4d39: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x1fd4d3e: mov    rax,QWORD PTR [r13+0x38]
    0x1fd4d42: mov    rcx,QWORD PTR [rsp+0x58]
    0x1fd4d47: lea    rdi,[rax+rcx*4]
    0x1fd4d4b: mov    rsi,r12
    0x1fd4d4e: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x1fd4d53: jmp    1fd4d7f
    0x1fd4d55: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd4d60: mov    rdx,QWORD PTR [rsp+0x48]
    0x1fd4d65: mov    rax,QWORD PTR [rdx+0x38]
    0x1fd4d69: movsxd rcx,r13d
    0x1fd4d6c: mov    r13,rdx
    0x1fd4d6f: lea    rdi,[rax+rcx*4]
    0x1fd4d73: mov    rsi,QWORD PTR [rip+0x1b3760e]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd4d7a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd4d7f: add    r14,0x8
    0x1fd4d83: cmp    r14,QWORD PTR [rsp+0x38]
    0x1fd4d88: jne    1fd49c0
    0x1fd4d8e: mov    rbx,QWORD PTR [rsp+0x18]
    0x1fd4d93: mov    rdi,rbx
    0x1fd4d96: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x1fd4d9b: test   al,al
    0x1fd4d9d: jne    1fd4db5
    0x1fd4d9f: mov    rax,QWORD PTR [rbx]
    0x1fd4da2: mov    rdi,rbx
    0x1fd4da5: call   QWORD PTR [rax+0x38]
    0x1fd4da8: mov    rdi,rax
    0x1fd4dab: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x1fd4db0: cmp    eax,0xffffffff
    0x1fd4db3: jne    1fd4dd7
    0x1fd4db5: mov    rax,QWORD PTR [rbx]
    0x1fd4db8: mov    rdi,rbx
    0x1fd4dbb: call   QWORD PTR [rax+0x38]
    0x1fd4dbe: mov    rdi,rax
    0x1fd4dc1: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x1fd4dc6: cmp    eax,0xffffffff
    0x1fd4dc9: jne    1fd4dd7
    0x1fd4dcb: mov    rdi,rbx
    0x1fd4dce: call   1fb8ec0 <GameCore::Map::Plot::Instance::IsCanyon() const@plt>
    0x1fd4dd3: test   al,al
    0x1fd4dd5: je     1fd4dee
    0x1fd4dd7: mov    BYTE PTR [r13+0x56],0x0
    0x1fd4ddc: add    rsp,0x188
    0x1fd4de3: pop    rbx
    0x1fd4de4: pop    r12
    0x1fd4de6: pop    r13
    0x1fd4de8: pop    r14
    0x1fd4dea: pop    r15
    0x1fd4dec: pop    rbp
    0x1fd4ded: ret
    0x1fd4dee: mov    rdi,QWORD PTR [rsp+0x30]
    0x1fd4df3: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x1fd4df8: mov    QWORD PTR [rsp+0x58],rax
    0x1fd4dfd: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fd4e02: mov    rbx,rax
    0x1fd4e05: mov    BYTE PTR [r13+0x56],0x0
    0x1fd4e0a: mov    rdi,rbx
    0x1fd4e0d: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x1fd4e12: mov    r12,rax
    0x1fd4e15: mov    rdi,rbx
    0x1fd4e18: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x1fd4e1d: mov    QWORD PTR [rsp+0x38],rax
    0x1fd4e22: cmp    r12,rax
    0x1fd4e25: je     1fd4ddc
    0x1fd4e27: mov    r14,QWORD PTR [rip+0x1b3755a]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd4e2e: jmp    1fd5220
    0x1fd4e33: mov    DWORD PTR [rsp+0x30],r14d
    0x1fd4e38: mov    rdi,QWORD PTR [r12]
    0x1fd4e3c: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x1fd4e41: xor    r15d,r15d
    0x1fd4e44: mov    ebx,0x0
    0x1fd4e49: test   rax,rax
    0x1fd4e4c: je     1fd4e77
    0x1fd4e4e: mov    rdi,QWORD PTR [rsp]
    0x1fd4e52: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x1fd4e57: mov    rbx,rax
    0x1fd4e5a: mov    rdi,QWORD PTR [r12]
    0x1fd4e5e: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x1fd4e63: mov    rdi,rax
    0x1fd4e66: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x1fd4e6b: mov    rdi,rbx
    0x1fd4e6e: mov    esi,eax
    0x1fd4e70: call   1f90c20 <GameCore::AI::Research::EstimatedTurnsToResearch(GameCore::TechTypes) const@plt>
    0x1fd4e75: mov    ebx,eax
    0x1fd4e77: mov    rdi,QWORD PTR [r12]
    0x1fd4e7b: call   1eaa870 <GameCore::Definition::Building::GetPrereqCivicReference() const@plt>
    0x1fd4e80: test   rax,rax
    0x1fd4e83: mov    r14,rbp
    0x1fd4e86: je     1fd4eb2
    0x1fd4e88: mov    rdi,QWORD PTR [rsp]
    0x1fd4e8c: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x1fd4e91: mov    rbp,rax
    0x1fd4e94: mov    rdi,QWORD PTR [r12]
    0x1fd4e98: call   1eaa870 <GameCore::Definition::Building::GetPrereqCivicReference() const@plt>
    0x1fd4e9d: mov    rdi,rax
    0x1fd4ea0: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x1fd4ea5: mov    rdi,rbp
    0x1fd4ea8: mov    esi,eax
    0x1fd4eaa: call   1e856c0 <GameCore::AI::CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes) const@plt>
    0x1fd4eaf: mov    r15d,eax
    0x1fd4eb2: cmp    ebx,r15d
    0x1fd4eb5: cmovge r15d,ebx
    0x1fd4eb9: mov    rdi,QWORD PTR [r12]
    0x1fd4ebd: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x1fd4ec2: test   rax,rax
    0x1fd4ec5: je     1fd4f8d
    0x1fd4ecb: mov    rbp,QWORD PTR [rsp+0x8]
    0x1fd4ed0: mov    rdi,rbp
    0x1fd4ed3: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fd4ed8: mov    rbx,rax
    0x1fd4edb: mov    rdi,QWORD PTR [r12]
    0x1fd4edf: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x1fd4ee4: mov    rdi,rax
    0x1fd4ee7: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x1fd4eec: mov    edx,0x1
    0x1fd4ef1: mov    ecx,0x1
    0x1fd4ef6: mov    rdi,rbx
    0x1fd4ef9: mov    esi,eax
    0x1fd4efb: call   1fb9148 <GameCore::City::Districts::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool) const@plt>
    0x1fd4f00: test   eax,eax
    0x1fd4f02: jne    1fd4f8d
    0x1fd4f08: mov    rdi,rbp
    0x1fd4f0b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd4f10: mov    r14,rax
    0x1fd4f13: mov    rdi,QWORD PTR [r12]
    0x1fd4f17: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x1fd4f1c: mov    rdi,rax
    0x1fd4f1f: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x1fd4f24: mov    ebx,eax
    0x1fd4f26: xor    esi,esi
    0x1fd4f28: lea    r13,[rsp+0xe0]
    0x1fd4f30: mov    rdi,r13
    0x1fd4f33: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd4f38: mov    edx,0xffffffff
    0x1fd4f3d: mov    ecx,0xffffffff
    0x1fd4f42: xor    r9d,r9d
    0x1fd4f45: mov    rdi,r14
    0x1fd4f48: mov    esi,ebx
    0x1fd4f4a: mov    r8,r13
    0x1fd4f4d: call   1f4a9f0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::DistrictTypes, GameCore::FeatureTypes, GameCore::ResourceTypes, FixedPointT<8u>, GameCore::Map::Plot::Instance const*) const@plt>
    0x1fd4f52: mov    ebx,eax
    0x1fd4f54: lea    r14d,[rbx+r15*1]
    0x1fd4f58: mov    rdi,rbp
    0x1fd4f5b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd4f60: mov    rdi,rax
    0x1fd4f63: call   1f9f840 <GameCore::City::BuildQueue::GetCurrentProductionDistrict() const@plt>
    0x1fd4f68: mov    ebp,eax
    0x1fd4f6a: mov    rdi,QWORD PTR [r12]
    0x1fd4f6e: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x1fd4f73: mov    rdi,rax
    0x1fd4f76: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x1fd4f7b: cmp    ebp,eax
    0x1fd4f7d: lea    r15d,[rbx+r15*1+0xa]
    0x1fd4f82: cmove  r15d,r14d
    0x1fd4f86: mov    r14,QWORD PTR [rip+0x1b373fb]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd4f8d: mov    rbp,QWORD PTR [rsp+0x8]
    0x1fd4f92: mov    rdi,rbp
    0x1fd4f95: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd4f9a: mov    rbx,rax
    0x1fd4f9d: xor    esi,esi
    0x1fd4f9f: lea    r13,[rsp+0xd8]
    0x1fd4fa7: mov    rdi,r13
    0x1fd4faa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd4faf: mov    ecx,0xffffffff
    0x1fd4fb4: mov    r8d,0xffffffff
    0x1fd4fba: mov    rdi,rbx
    0x1fd4fbd: mov    ebx,DWORD PTR [rsp+0x30]
    0x1fd4fc1: mov    esi,ebx
    0x1fd4fc3: mov    rdx,r13
    0x1fd4fc6: call   1e316c0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::BuildingTypes, FixedPointT<8u>, GameCore::FeatureTypes, GameCore::ResourceTypes) const@plt>
    0x1fd4fcb: mov    r13d,eax
    0x1fd4fce: add    r13d,r15d
    0x1fd4fd1: cmp    BYTE PTR [rsp+0x17],0x0
    0x1fd4fd6: jne    1fd4ff5
    0x1fd4fd8: mov    rdi,rbp
    0x1fd4fdb: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd4fe0: mov    rdi,rax
    0x1fd4fe3: call   1ee1de0 <GameCore::City::BuildQueue::GetCurrentProductionBuilding() const@plt>
    0x1fd4fe8: lea    ecx,[r13+0xa]
    0x1fd4fec: cmp    eax,ebx
    0x1fd4fee: cmove  ecx,r13d
    0x1fd4ff2: mov    r13d,ecx
    0x1fd4ff5: mov    rdi,QWORD PTR [r12]
    0x1fd4ff9: call   1fa5780 <GameCore::Definition::Building::GetPrereqBuildingCollection() const@plt>
    0x1fd4ffe: mov    rbx,rax
    0x1fd5001: mov    rdi,rbx
    0x1fd5004: call   1f385e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::begin() const@plt>
    0x1fd5009: mov    rbp,rax
    0x1fd500c: mov    rdi,rbx
    0x1fd500f: call   1fb3a90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::end() const@plt>
    0x1fd5014: mov    r15,rax
    0x1fd5017: cmp    rbp,r15
    0x1fd501a: mov    QWORD PTR [rsp+0x28],r15
    0x1fd501f: je     1fd5147
    0x1fd5025: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd5030: cmp    QWORD PTR [rbp+0x0],0x0
    0x1fd5035: je     1fd513a
    0x1fd503b: mov    rdi,QWORD PTR [rsp+0x8]
    0x1fd5040: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x1fd5045: mov    rbx,rax
    0x1fd5048: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd504c: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x1fd5051: mov    rdi,rbx
    0x1fd5054: mov    esi,eax
    0x1fd5056: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x1fd505b: test   al,al
    0x1fd505d: jne    1fd513a
    0x1fd5063: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd5067: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x1fd506c: xor    ebx,ebx
    0x1fd506e: mov    r14d,0x0
    0x1fd5074: test   rax,rax
    0x1fd5077: je     1fd50a3
    0x1fd5079: mov    rdi,QWORD PTR [rsp]
    0x1fd507d: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x1fd5082: mov    r14,rax
    0x1fd5085: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd5089: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x1fd508e: mov    rdi,rax
    0x1fd5091: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x1fd5096: mov    rdi,r14
    0x1fd5099: mov    esi,eax
    0x1fd509b: call   1f90c20 <GameCore::AI::Research::EstimatedTurnsToResearch(GameCore::TechTypes) const@plt>
    0x1fd50a0: mov    r14d,eax
    0x1fd50a3: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd50a7: call   1eaa870 <GameCore::Definition::Building::GetPrereqCivicReference() const@plt>
    0x1fd50ac: test   rax,rax
    0x1fd50af: je     1fd50da
    0x1fd50b1: mov    rdi,QWORD PTR [rsp]
    0x1fd50b5: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x1fd50ba: mov    rbx,rax
    0x1fd50bd: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd50c1: call   1eaa870 <GameCore::Definition::Building::GetPrereqCivicReference() const@plt>
    0x1fd50c6: mov    rdi,rax
    0x1fd50c9: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x1fd50ce: mov    rdi,rbx
    0x1fd50d1: mov    esi,eax
    0x1fd50d3: call   1e856c0 <GameCore::AI::CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes) const@plt>
    0x1fd50d8: mov    ebx,eax
    0x1fd50da: cmp    r14d,ebx
    0x1fd50dd: cmovge ebx,r14d
    0x1fd50e1: add    ebx,r13d
    0x1fd50e4: mov    rdi,QWORD PTR [rsp+0x8]
    0x1fd50e9: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd50ee: mov    r14,rax
    0x1fd50f1: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd50f5: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x1fd50fa: mov    r13d,eax
    0x1fd50fd: xor    esi,esi
    0x1fd50ff: lea    r15,[rsp+0xd0]
    0x1fd5107: mov    rdi,r15
    0x1fd510a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd510f: mov    ecx,0xffffffff
    0x1fd5114: mov    r8d,0xffffffff
    0x1fd511a: mov    rdi,r14
    0x1fd511d: mov    esi,r13d
    0x1fd5120: mov    rdx,r15
    0x1fd5123: call   1e316c0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::BuildingTypes, FixedPointT<8u>, GameCore::FeatureTypes, GameCore::ResourceTypes) const@plt>
    0x1fd5128: mov    r13d,eax
    0x1fd512b: add    r13d,ebx
    0x1fd512e: mov    r14,QWORD PTR [rip+0x1b37253]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd5135: mov    r15,QWORD PTR [rsp+0x28]
    0x1fd513a: add    rbp,0x8
    0x1fd513e: cmp    r15,rbp
    0x1fd5141: jne    1fd5030
    0x1fd5147: test   r13d,r13d
    0x1fd514a: js     1fd51e4
    0x1fd5150: lea    rbp,[rsp+0xc8]
    0x1fd5158: mov    rdi,rbp
    0x1fd515b: lea    rsi,[rsp+0x20]
    0x1fd5160: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fd5165: lea    rbx,[rsp+0x50]
    0x1fd516a: mov    rdi,rbx
    0x1fd516d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1fd5172: lea    rax,[rsp+0x80]
    0x1fd517a: mov    rdi,rax
    0x1fd517d: mov    esi,DWORD PTR [rsp+0x30]
    0x1fd5181: mov    rdx,rbp
    0x1fd5184: mov    ecx,r13d
    0x1fd5187: mov    r8d,DWORD PTR [rsp+0x44]
    0x1fd518c: mov    r9,QWORD PTR [rsp]
    0x1fd5190: push   rbx
    0x1fd5191: mov    r15,QWORD PTR [rsp+0x10]
    0x1fd5196: push   r15
    0x1fd5198: call   1eaeca0 <GameCore::AI::ValueManager::NetValue(GameCore::BuildingTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&, GameCore::PlotCoord const&)@plt>
    0x1fd519d: add    rsp,0x10
    0x1fd51a1: mov    r13,QWORD PTR [rsp+0x48]
    0x1fd51a6: mov    rax,QWORD PTR [r13+0x28]
    0x1fd51aa: mov    rcx,QWORD PTR [rsp+0x68]
    0x1fd51af: lea    rdi,[rax+rcx*4]
    0x1fd51b3: lea    rsi,[rsp+0x80]
    0x1fd51bb: jmp    1fd5687
    0x1fd51c0: mov    rax,QWORD PTR [r13+0x28]
    0x1fd51c4: movsxd rcx,r14d
    0x1fd51c7: lea    rdi,[rax+rcx*4]
    0x1fd51cb: mov    r14,QWORD PTR [rip+0x1b371b6]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd51d2: mov    rsi,r14
    0x1fd51d5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd51da: mov    BYTE PTR [r13+0x56],0x1
    0x1fd51df: jmp    1fd568c
    0x1fd51e4: mov    r13,QWORD PTR [rsp+0x48]
    0x1fd51e9: mov    rax,QWORD PTR [r13+0x28]
    0x1fd51ed: mov    rcx,QWORD PTR [rsp+0x68]
    0x1fd51f2: lea    rdi,[rax+rcx*4]
    0x1fd51f6: mov    rsi,r14
    0x1fd51f9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd51fe: mov    r15,QWORD PTR [rsp+0x8]
    0x1fd5203: jmp    1fd568c
    0x1fd5208: mov    rax,QWORD PTR [r13+0x28]
    0x1fd520c: movsxd rcx,DWORD PTR [rsp+0x30]
    0x1fd5211: jmp    1fd5679
    0x1fd5216: cs nop WORD PTR [rax+rax*1+0x0]
    0x1fd5220: mov    rdi,QWORD PTR [r12]
    0x1fd5224: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x1fd5229: mov    ebx,eax
    0x1fd522b: mov    rdi,QWORD PTR [r12]
    0x1fd522f: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x1fd5234: test   al,al
    0x1fd5236: je     1fd5243
    0x1fd5238: cmp    BYTE PTR [r13+0x6c],0x0
    0x1fd523d: je     1fd54e0
    0x1fd5243: mov    rdi,QWORD PTR [r12]
    0x1fd5247: call   1eb3090 <GameCore::Definition::Building::IsRequiresPlacement() const@plt>
    0x1fd524c: test   al,al
    0x1fd524e: je     1fd5430
    0x1fd5254: mov    rdi,QWORD PTR [r12]
    0x1fd5258: call   1eb0150 <GameCore::Definition::Building::GetMaxWorldInstances() const@plt>
    0x1fd525d: test   eax,eax
    0x1fd525f: jle    1fd527f
    0x1fd5261: mov    edi,ebx
    0x1fd5263: call   1e11920 <GameCore::City::Manager::GetNumBuildings(GameCore::BuildingTypes)@plt>
    0x1fd5268: mov    ebp,ebx
    0x1fd526a: mov    ebx,eax
    0x1fd526c: mov    rdi,QWORD PTR [r12]
    0x1fd5270: call   1eb0150 <GameCore::Definition::Building::GetMaxWorldInstances() const@plt>
    0x1fd5275: cmp    ebx,eax
    0x1fd5277: mov    ebx,ebp
    0x1fd5279: jge    1fd54e0
    0x1fd527f: mov    rdi,QWORD PTR [r12]
    0x1fd5283: call   1e86060 <GameCore::Definition::Building::GetMaxPlayerInstances() const@plt>
    0x1fd5288: test   eax,eax
    0x1fd528a: jle    1fd52b6
    0x1fd528c: mov    rdi,QWORD PTR [rsp]
    0x1fd5290: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fd5295: mov    rdi,rax
    0x1fd5298: mov    esi,ebx
    0x1fd529a: call   1e72e20 <GameCore::Player::Cities::GetNumBuildings(GameCore::BuildingTypes) const@plt>
    0x1fd529f: mov    ebp,ebx
    0x1fd52a1: mov    ebx,eax
    0x1fd52a3: mov    rdi,QWORD PTR [r12]
    0x1fd52a7: call   1e86060 <GameCore::Definition::Building::GetMaxPlayerInstances() const@plt>
    0x1fd52ac: cmp    ebx,eax
    0x1fd52ae: mov    ebx,ebp
    0x1fd52b0: jge    1fd54e0
    0x1fd52b6: mov    rdi,QWORD PTR [r12]
    0x1fd52ba: call   1e131e0 <GameCore::Definition::Building::GetAdjacentDistrictReference() const@plt>
    0x1fd52bf: test   rax,rax
    0x1fd52c2: mov    DWORD PTR [rsp+0x30],ebx
    0x1fd52c6: je     1fd54f0
    0x1fd52cc: mov    rdi,QWORD PTR [r12]
    0x1fd52d0: call   1e131e0 <GameCore::Definition::Building::GetAdjacentDistrictReference() const@plt>
    0x1fd52d5: mov    rdi,rax
    0x1fd52d8: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x1fd52dd: mov    ebx,eax
    0x1fd52df: mov    rdi,r15
    0x1fd52e2: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fd52e7: xor    ebp,ebp
    0x1fd52e9: xor    edx,edx
    0x1fd52eb: mov    ecx,0x1
    0x1fd52f0: mov    rdi,rax
    0x1fd52f3: mov    esi,ebx
    0x1fd52f5: call   1fb9148 <GameCore::City::Districts::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool) const@plt>
    0x1fd52fa: mov    r14d,0x0
    0x1fd5300: test   eax,eax
    0x1fd5302: jg     1fd54f6
    0x1fd5308: mov    rdi,QWORD PTR [r12]
    0x1fd530c: call   1e131e0 <GameCore::Definition::Building::GetAdjacentDistrictReference() const@plt>
    0x1fd5311: mov    rdi,rax
    0x1fd5314: call   1e36cb0 <GameCore::Definition::District::IsRequiresPopulation() const@plt>
    0x1fd5319: test   al,al
    0x1fd531b: je     1fd5359
    0x1fd531d: mov    rdi,r15
    0x1fd5320: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fd5325: mov    rdi,rax
    0x1fd5328: call   1ece160 <GameCore::City::Districts::GetNumAllowedDistricts() const@plt>
    0x1fd532d: mov    ebp,eax
    0x1fd532f: mov    rdi,r15
    0x1fd5332: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x1fd5337: mov    esi,0x1
    0x1fd533c: xor    edx,edx
    0x1fd533e: mov    ecx,0x1
    0x1fd5343: xor    r8d,r8d
    0x1fd5346: xor    r9d,r9d
    0x1fd5349: mov    rdi,rax
    0x1fd534c: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x1fd5351: cmp    ebp,eax
    0x1fd5353: jge    1fd5208
    0x1fd5359: mov    rdi,r15
    0x1fd535c: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd5361: mov    rbp,rax
    0x1fd5364: xor    r14d,r14d
    0x1fd5367: xor    esi,esi
    0x1fd5369: lea    r15,[rsp+0xc0]
    0x1fd5371: mov    rdi,r15
    0x1fd5374: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd5379: mov    edx,0xffffffff
    0x1fd537e: mov    ecx,0xffffffff
    0x1fd5383: xor    r9d,r9d
    0x1fd5386: mov    rdi,rbp
    0x1fd5389: mov    esi,ebx
    0x1fd538b: mov    r8,r15
    0x1fd538e: call   1f4a9f0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::DistrictTypes, GameCore::FeatureTypes, GameCore::ResourceTypes, FixedPointT<8u>, GameCore::Map::Plot::Instance const*) const@plt>
    0x1fd5393: mov    r15d,eax
    0x1fd5396: mov    rdi,QWORD PTR [rsp+0x60]
    0x1fd539b: mov    esi,ebx
    0x1fd539d: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x1fd53a2: mov    rbx,rax
    0x1fd53a5: mov    rdi,rbx
    0x1fd53a8: call   1ece760 <GameCore::Definition::District::GetPrereqTechReference() const@plt>
    0x1fd53ad: mov    ebp,0x0
    0x1fd53b2: test   rax,rax
    0x1fd53b5: je     1fd53df
    0x1fd53b7: mov    rdi,QWORD PTR [rsp]
    0x1fd53bb: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x1fd53c0: mov    rbp,rax
    0x1fd53c3: mov    rdi,rbx
    0x1fd53c6: call   1ece760 <GameCore::Definition::District::GetPrereqTechReference() const@plt>
    0x1fd53cb: mov    rdi,rax
    0x1fd53ce: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x1fd53d3: mov    rdi,rbp
    0x1fd53d6: mov    esi,eax
    0x1fd53d8: call   1f90c20 <GameCore::AI::Research::EstimatedTurnsToResearch(GameCore::TechTypes) const@plt>
    0x1fd53dd: mov    ebp,eax
    0x1fd53df: mov    rdi,rbx
    0x1fd53e2: call   1f7ce30 <GameCore::Definition::District::GetPrereqCivicReference() const@plt>
    0x1fd53e7: test   rax,rax
    0x1fd53ea: je     1fd5415
    0x1fd53ec: mov    rdi,QWORD PTR [rsp]
    0x1fd53f0: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x1fd53f5: mov    r14,rax
    0x1fd53f8: mov    rdi,rbx
    0x1fd53fb: call   1f7ce30 <GameCore::Definition::District::GetPrereqCivicReference() const@plt>
    0x1fd5400: mov    rdi,rax
    0x1fd5403: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x1fd5408: mov    rdi,r14
    0x1fd540b: mov    esi,eax
    0x1fd540d: call   1e856c0 <GameCore::AI::CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes) const@plt>
    0x1fd5412: mov    r14d,eax
    0x1fd5415: cmp    ebp,r14d
    0x1fd5418: cmovge r14d,ebp
    0x1fd541c: add    r14d,r15d
    0x1fd541f: xor    ebp,ebp
    0x1fd5421: mov    r15,QWORD PTR [rsp+0x8]
    0x1fd5426: jmp    1fd54f6
    0x1fd542b: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fd5430: mov    rax,QWORD PTR [r13+0x28]
    0x1fd5434: movsxd rbp,ebx
    0x1fd5437: lea    rdi,[rax+rbp*4]
    0x1fd543b: mov    rsi,r14
    0x1fd543e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd5443: mov    rdi,r15
    0x1fd5446: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x1fd544b: mov    rdi,rax
    0x1fd544e: mov    rsi,QWORD PTR [rsp+0xa8]
    0x1fd5456: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x1fd545b: test   al,al
    0x1fd545d: je     1fd568c
    0x1fd5463: mov    rdi,QWORD PTR [rsp]
    0x1fd5467: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fd546c: mov    rdi,rax
    0x1fd546f: mov    esi,ebx
    0x1fd5471: call   1f87190 <GameCore::Player::Cities::CanEverConstruct(GameCore::BuildingTypes) const@plt>
    0x1fd5476: test   al,al
    0x1fd5478: je     1fd568c
    0x1fd547e: mov    QWORD PTR [rsp+0x68],rbp
    0x1fd5483: mov    rbp,r14
    0x1fd5486: mov    r14d,ebx
    0x1fd5489: lea    rbx,[rsp+0x120]
    0x1fd5491: mov    rdi,rbx
    0x1fd5494: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x1fd5499: mov    rdi,r15
    0x1fd549c: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd54a1: mov    ecx,0x0
    0x1fd54a6: mov    r8d,0x0
    0x1fd54ac: mov    r9d,0x0
    0x1fd54b2: mov    rdi,rax
    0x1fd54b5: mov    esi,r14d
    0x1fd54b8: mov    rdx,rbx
    0x1fd54bb: push   0x0
    0x1fd54bd: push   0x0
    0x1fd54bf: call   1efe120 <GameCore::City::BuildQueue::CanConstruct(GameCore::BuildingTypes, GameCore::Requirements::Results&, bool, bool, bool, bool, bool) const@plt>
    0x1fd54c4: add    rsp,0x10
    0x1fd54c8: cmp    BYTE PTR [rsp+0x121],0x0
    0x1fd54d0: je     1fd4e33
    0x1fd54d6: mov    r14,rbp
    0x1fd54d9: jmp    1fd568c
    0x1fd54de: xchg   ax,ax
    0x1fd54e0: mov    rax,QWORD PTR [r13+0x28]
    0x1fd54e4: movsxd rcx,ebx
    0x1fd54e7: lea    rdi,[rax+rcx*4]
    0x1fd54eb: jmp    1fd5684
    0x1fd54f0: xor    r14d,r14d
    0x1fd54f3: mov    bpl,0x1
    0x1fd54f6: mov    rdi,QWORD PTR [rsp+0xa0]
    0x1fd54fe: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x1fd5503: movzx  ebp,bpl
    0x1fd5507: mov    r8d,0x1
    0x1fd550d: mov    r9d,0x1
    0x1fd5513: mov    rdi,QWORD PTR [rsp+0x58]
    0x1fd5518: mov    rsi,QWORD PTR [rsp+0x18]
    0x1fd551d: mov    ebx,DWORD PTR [rsp+0x30]
    0x1fd5521: mov    edx,ebx
    0x1fd5523: mov    ecx,eax
    0x1fd5525: push   r15
    0x1fd5527: push   0x0
    0x1fd5529: push   rbp
    0x1fd552a: push   0x1
    0x1fd552c: call   1edde00 <GameCore::Map::Improvement::Builder::CanHaveWonder(GameCore::Map::Plot::Instance const*, GameCore::BuildingTypes, GameCore::PlayerTypes, bool, bool, bool, bool, bool, GameCore::City::Instance const*) const@plt>
    0x1fd5531: add    rsp,0x20
    0x1fd5535: test   al,al
    0x1fd5537: je     1fd5672
    0x1fd553d: mov    rdi,QWORD PTR [r12]
    0x1fd5541: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x1fd5546: xor    ebx,ebx
    0x1fd5548: mov    ebp,0x0
    0x1fd554d: test   rax,rax
    0x1fd5550: je     1fd557b
    0x1fd5552: mov    rdi,QWORD PTR [rsp]
    0x1fd5556: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x1fd555b: mov    rbp,rax
    0x1fd555e: mov    rdi,QWORD PTR [r12]
    0x1fd5562: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x1fd5567: mov    rdi,rax
    0x1fd556a: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x1fd556f: mov    rdi,rbp
    0x1fd5572: mov    esi,eax
    0x1fd5574: call   1f90c20 <GameCore::AI::Research::EstimatedTurnsToResearch(GameCore::TechTypes) const@plt>
    0x1fd5579: mov    ebp,eax
    0x1fd557b: mov    rdi,QWORD PTR [r12]
    0x1fd557f: call   1eaa870 <GameCore::Definition::Building::GetPrereqCivicReference() const@plt>
    0x1fd5584: test   rax,rax
    0x1fd5587: je     1fd55b2
    0x1fd5589: mov    rdi,QWORD PTR [rsp]
    0x1fd558d: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x1fd5592: mov    rbx,rax
    0x1fd5595: mov    rdi,QWORD PTR [r12]
    0x1fd5599: call   1eaa870 <GameCore::Definition::Building::GetPrereqCivicReference() const@plt>
    0x1fd559e: mov    rdi,rax
    0x1fd55a1: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x1fd55a6: mov    rdi,rbx
    0x1fd55a9: mov    esi,eax
    0x1fd55ab: call   1e856c0 <GameCore::AI::CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes) const@plt>
    0x1fd55b0: mov    ebx,eax
    0x1fd55b2: cmp    ebp,ebx
    0x1fd55b4: cmovge ebx,ebp
    0x1fd55b7: add    ebx,r14d
    0x1fd55ba: mov    rdi,r15
    0x1fd55bd: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fd55c2: mov    rbp,rax
    0x1fd55c5: xor    esi,esi
    0x1fd55c7: lea    r14,[rsp+0x78]
    0x1fd55cc: mov    rdi,r14
    0x1fd55cf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fd55d4: mov    ecx,0xffffffff
    0x1fd55d9: mov    r8d,0xffffffff
    0x1fd55df: mov    rdi,rbp
    0x1fd55e2: mov    r14d,DWORD PTR [rsp+0x30]
    0x1fd55e7: mov    esi,r14d
    0x1fd55ea: lea    rdx,[rsp+0x78]
    0x1fd55ef: call   1e316c0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::BuildingTypes, FixedPointT<8u>, GameCore::FeatureTypes, GameCore::ResourceTypes) const@plt>
    0x1fd55f4: mov    ebp,eax
    0x1fd55f6: add    ebp,ebx
    0x1fd55f8: js     1fd51c0
    0x1fd55fe: lea    rbx,[rsp+0x70]
    0x1fd5603: mov    rdi,rbx
    0x1fd5606: lea    rsi,[rsp+0x20]
    0x1fd560b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fd5610: lea    rbx,[rsp+0x120]
    0x1fd5618: mov    rdi,rbx
    0x1fd561b: mov    rsi,QWORD PTR [rsp+0x18]
    0x1fd5620: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x1fd5625: lea    rax,[rsp+0x50]
    0x1fd562a: mov    rdi,rax
    0x1fd562d: mov    esi,r14d
    0x1fd5630: lea    rdx,[rsp+0x70]
    0x1fd5635: mov    ecx,ebp
    0x1fd5637: mov    r8d,DWORD PTR [rsp+0x94]
    0x1fd563f: mov    r9,QWORD PTR [rsp]
    0x1fd5643: push   rbx
    0x1fd5644: push   r15
    0x1fd5646: call   1eaeca0 <GameCore::AI::ValueManager::NetValue(GameCore::BuildingTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&, GameCore::PlotCoord const&)@plt>
    0x1fd564b: add    rsp,0x10
    0x1fd564f: mov    rax,QWORD PTR [r13+0x28]
    0x1fd5653: movsxd rcx,r14d
    0x1fd5656: lea    rdi,[rax+rcx*4]
    0x1fd565a: lea    rsi,[rsp+0x50]
    0x1fd565f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd5664: mov    BYTE PTR [r13+0x56],0x1
    0x1fd5669: mov    r14,QWORD PTR [rip+0x1b36d18]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd5670: jmp    1fd568c
    0x1fd5672: mov    rax,QWORD PTR [r13+0x28]
    0x1fd5676: movsxd rcx,ebx
    0x1fd5679: lea    rdi,[rax+rcx*4]
    0x1fd567d: mov    r14,QWORD PTR [rip+0x1b36d04]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd5684: mov    rsi,r14
    0x1fd5687: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd568c: add    r12,0x8
    0x1fd5690: cmp    r12,QWORD PTR [rsp+0x38]
    0x1fd5695: jne    1fd5220
    0x1fd569b: jmp    1fd4ddc
    0x1fd56a0: mov    rbx,QWORD PTR [rsp+0x30]
    0x1fd56a5: mov    rdi,rbx
    0x1fd56a8: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x1fd56ad: mov    r14,rax
    0x1fd56b0: mov    rdi,rbx
    0x1fd56b3: call   1f401c0 <GameCore::Map::Instance::GetImprovementYields() const@plt>
    0x1fd56b8: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x1fd56bd: mov    rbx,rax
    0x1fd56c0: mov    rdi,QWORD PTR [rsp+0x8]
    0x1fd56c5: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x1fd56ca: mov    r15d,eax
    0x1fd56cd: mov    BYTE PTR [r13+0x54],0x0
    0x1fd56d2: mov    rdi,rbx
    0x1fd56d5: call   1e7a2e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin() const@plt>
    0x1fd56da: mov    rbp,rax
    0x1fd56dd: mov    rdi,rbx
    0x1fd56e0: call   1e4bc70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() const@plt>
    0x1fd56e5: mov    r12,rax
    0x1fd56e8: cmp    rbp,r12
    0x1fd56eb: je     1fd44fb
    0x1fd56f1: mov    QWORD PTR [rsp+0x38],r14
    0x1fd56f6: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd56fa: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x1fd56ff: mov    ebx,eax
    0x1fd5701: mov    edx,0xffffffff
    0x1fd5706: mov    ecx,0x1
    0x1fd570b: mov    edi,ebx
    0x1fd570d: mov    esi,r15d
    0x1fd5710: call   1f64700 <GameCore::Map::Improvement::Builder::CanBuildImprovement(GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::UnitTypes, bool)@plt>
    0x1fd5715: test   al,al
    0x1fd5717: je     1fd5834
    0x1fd571d: mov    r8d,0x1
    0x1fd5723: mov    rdi,r14
    0x1fd5726: mov    rsi,QWORD PTR [rsp+0x18]
    0x1fd572b: mov    edx,ebx
    0x1fd572d: mov    ecx,r15d
    0x1fd5730: call   1e3fb40 <GameCore::Map::Improvement::Builder::CanHaveImprovement(GameCore::Map::Plot::Instance const*, GameCore::ImprovementTypes, GameCore::PlayerTypes, bool) const@plt>
    0x1fd5735: test   al,al
    0x1fd5737: je     1fd5834
    0x1fd573d: mov    BYTE PTR [r13+0x54],0x1
    0x1fd5742: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd5746: call   1ef74e0 <GameCore::Definition::Improvement::GetPrereqTechReference() const@plt>
    0x1fd574b: xor    r13d,r13d
    0x1fd574e: mov    r14d,0x0
    0x1fd5754: test   rax,rax
    0x1fd5757: je     1fd5783
    0x1fd5759: mov    rdi,QWORD PTR [rsp]
    0x1fd575d: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x1fd5762: mov    r14,rax
    0x1fd5765: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd5769: call   1ef74e0 <GameCore::Definition::Improvement::GetPrereqTechReference() const@plt>
    0x1fd576e: mov    rdi,rax
    0x1fd5771: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x1fd5776: mov    rdi,r14
    0x1fd5779: mov    esi,eax
    0x1fd577b: call   1f90c20 <GameCore::AI::Research::EstimatedTurnsToResearch(GameCore::TechTypes) const@plt>
    0x1fd5780: mov    r14d,eax
    0x1fd5783: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd5787: call   1eabd00 <GameCore::Definition::Improvement::GetPrereqCivicReference() const@plt>
    0x1fd578c: test   rax,rax
    0x1fd578f: je     1fd57bb
    0x1fd5791: mov    rdi,QWORD PTR [rsp]
    0x1fd5795: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x1fd579a: mov    r13,rax
    0x1fd579d: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd57a1: call   1eabd00 <GameCore::Definition::Improvement::GetPrereqCivicReference() const@plt>
    0x1fd57a6: mov    rdi,rax
    0x1fd57a9: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x1fd57ae: mov    rdi,r13
    0x1fd57b1: mov    esi,eax
    0x1fd57b3: call   1e856c0 <GameCore::AI::CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes) const@plt>
    0x1fd57b8: mov    r13d,eax
    0x1fd57bb: cmp    r14d,r13d
    0x1fd57be: cmovge r13d,r14d
    0x1fd57c2: test   r13d,r13d
    0x1fd57c5: js     1fd5855
    0x1fd57cb: lea    r14,[rsp+0x90]
    0x1fd57d3: mov    rdi,r14
    0x1fd57d6: lea    rsi,[rsp+0x20]
    0x1fd57db: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fd57e0: sub    rsp,0x8
    0x1fd57e4: mov    r14d,r15d
    0x1fd57e7: mov    r15,r12
    0x1fd57ea: lea    r12,[rsp+0x128]
    0x1fd57f2: mov    rdi,r12
    0x1fd57f5: mov    esi,ebx
    0x1fd57f7: lea    rdx,[rsp+0x98]
    0x1fd57ff: mov    ecx,r13d
    0x1fd5802: mov    r8d,DWORD PTR [rsp+0x4c]
    0x1fd5807: mov    r9,QWORD PTR [rsp+0x20]
    0x1fd580c: push   QWORD PTR [rsp+0x10]
    0x1fd5810: call   1e7b740 <GameCore::AI::ValueManager::NetValue(GameCore::ImprovementTypes, FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&)@plt>
    0x1fd5815: add    rsp,0x10
    0x1fd5819: mov    r13,QWORD PTR [rsp+0x48]
    0x1fd581e: mov    rax,QWORD PTR [r13+0x30]
    0x1fd5822: movsxd rcx,ebx
    0x1fd5825: lea    rdi,[rax+rcx*4]
    0x1fd5829: mov    rsi,r12
    0x1fd582c: mov    r12,r15
    0x1fd582f: mov    r15d,r14d
    0x1fd5832: jmp    1fd586c
    0x1fd5834: mov    rbx,QWORD PTR [r13+0x30]
    0x1fd5838: mov    rdi,QWORD PTR [rbp+0x0]
    0x1fd583c: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x1fd5841: mov    eax,eax
    0x1fd5843: lea    rdi,[rbx+rax*4]
    0x1fd5847: mov    rsi,QWORD PTR [rip+0x1b36b3a]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd584e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd5853: jmp    1fd5876
    0x1fd5855: mov    r13,QWORD PTR [rsp+0x48]
    0x1fd585a: mov    rax,QWORD PTR [r13+0x30]
    0x1fd585e: movsxd rcx,ebx
    0x1fd5861: lea    rdi,[rax+rcx*4]
    0x1fd5865: mov    rsi,QWORD PTR [rip+0x1b36b1c]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x1fd586c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fd5871: mov    r14,QWORD PTR [rsp+0x38]
    0x1fd5876: add    rbp,0x8
    0x1fd587a: cmp    r12,rbp
    0x1fd587d: jne    1fd56f6
    0x1fd5883: jmp    1fd44fb
    */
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
                !zoning || !zoning->player.CanEverZone(type)) continue;
            if (tile.GetDistrictType() != type && (!zoning->sites ||
                !zoning->sites->world.CanHaveDistrict(site, type, player, {true, true, true, validFeature}, city))) continue;
            info.CanBuildDistrict = true;
            if (!active || !active->global_ai || active->global_ai->m_valueHorizons.size() < 2 ||
                !terrain || &terrain->world.build != builder || !rates ||
                index >= city->queue.districts_q8.size() || index >= city->queue.district_multipliers_q8.size() ||
                index >= zoning->player.costs.size()) continue;
            const auto& resolved = zoning->player.definitions[index];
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
    if ((center || !district) && tile.GetWonderType() == -1 && !tile.IsCanyon() && city->GetLocation() == m_plot) {
        const auto* rates = build ? build->yields : nullptr;
        if (!rates && city->yields) rates = &*city->yields;
        if (rates) evaluateBuildings(info, *city, *world, *rates, m_evaluateWonders);
    }
    // Placed buildings and wonders use the separate LONG horizon branch.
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
