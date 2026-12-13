#include "c6/ai_cities.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace c6::ai_cities {
namespace {

using Kind = ProductionKind;

Int sub(Int a, Int b) {
    return static_cast<Int>(static_cast<Id>(a) - b);
}

const PlayerTurn& owner(const CityManager& manager) {
    return manager.operations.Turns().players.at(manager.roster.player.owner);
}

void run(Step step, CityBuild& build) {
    if (build.manager.run) build.manager.run(step, build);
}

bool start(CityBuild& build, const BuildRequest& request, Int value) {
    auto& queue = build.city().queue;
    auto& ops = build.manager.operations;
    if (!ops.CanStart(queue, request)) return false;
    // The second admission check inside Add can fail. XP2 still records
    // the value and returns success after calling the command manager.
    ops.Add(queue, request, BuildInsertMode::back);
    build.default_value_q8 = value;
    return true;
}

} // namespace

Record& CityBuild::city() const {
    auto& player = manager.roster.player;
    return player.world.cities.players.at(player.owner).cities.at(id);
}

CityBuild& CityManager::state(Id id) {
    auto [it, inserted] = builds.try_emplace(id, *this, id);
    if (inserted && configure) configure(it->second);
    return it->second;
}

std::vector<CityBuild*> CityManager::ordered() {
    auto& player = roster.player;
    std::erase_if(builds, [&](const auto& entry) { return !player.world.Find({player.owner, entry.first}); });
    std::vector<CityBuild*> result;
    for (auto id : roster.CityOrder()) result.push_back(&state(id));
    return result;
}

namespace {

// A copied callback keeps its subscription identity. Overwriting a native
// handle does not remove the prior slot, so borrow the receiver weakly.
template<class Callback>
struct CitySlot {
    std::shared_ptr<int> key;
    Callback call;
    template<class... Args>
    auto operator()(Args&&... args) const { return call(std::forward<Args>(args)...); }
};

template<class List, class Callback>
std::function<void()> subscribe(AIControl& control, List& list, Callback call) {
    using Slot = CitySlot<Callback>;
    auto key = std::make_shared<int>();
    list.emplace_back(Slot{key, std::move(call)});
    std::weak_ptr<void> lifetime = control.signal_lifetime;
    return [&list, key, lifetime] {
        if (lifetime.expired()) return;
        std::erase_if(list, [&](const auto& entry) {
            const auto* listener = [&] {
                if constexpr (std::is_same_v<List, decltype(AIControl::listeners)>)
                    return std::get_if<AIControl::Listener>(&entry);
                else return &entry;
            }();
            const auto* slot = listener ? listener->template target<Slot>() : nullptr;
            return slot && slot->key == key;
        });
    };
}

} // namespace

CityManager::~CityManager() {
    receiver_lifetime.reset();
    for (auto& remove : disconnect) if (remove) remove();
    if (roster.city_manager == this) roster.city_manager = nullptr;
}

// Linux XP2 RVA 0x1fcf740
void CityManager::Initialize(AIControl& next) {
    init_state = Initialization::initializing;
    builds.clear();
    roster.city_manager = this;
    roster.manager.ai_control = &next;
    next.player = roster.player.owner;
    next.human = owner(*this).human;
    std::weak_ptr<CityManager> self = std::shared_ptr<CityManager>(receiver_lifetime, this);
    disconnect[0] = subscribe(next, next.listeners, [self](Int priority, bool first, Random& gameplay) {
        if (auto m = self.lock()) m->DoTurnActivate(priority, first, gameplay);
    });
    disconnect[1] = subscribe(next, next.update, [self](Int priority) {
        auto m = self.lock();
        return !m || m->DoTurn(priority);
    });
    disconnect[2] = subscribe(next, next.finish, [self](Int priority) {
        if (auto m = self.lock()) m->DoTurnDeactivate(priority);
    });
    disconnect[3] = subscribe(next, next.begin, [self](Int priority) {
        auto m = self.lock();
        return m && m->StartTurn(priority);
    });
    disconnect[4] = subscribe(next, next.off_turn, [self](CheckTime check) {
        auto m = self.lock();
        return m ? m->DoOffTurn(check ? std::move(check) : m->check_time) : Status::idle;
    });
    yields_calculated = false;
    init_state = Initialization::initialized;
}

// Linux XP2 RVA 0x1fcfbb0
bool CityManager::StartTurn(Int) {
    for (auto* build : ordered()) {
        build->done_off_turn = false;
        build->evaluation.ResetTurn();
    }
    yields_calculated = false;
    return true;
}

// Linux XP2 RVA 0x1fcffa0
bool CityManager::IsDoneOffTurn() const {
    bool done = true;
    for (auto id : roster.CityOrder()) {
        auto it = builds.find(id);
        done &= it != builds.end() && it->second.HasAnalyzedSurroundings();
    }
    return done;
}

// Linux XP2 RVA 0x1fcfc60
Status CityManager::DoOffTurn(CheckTime check) {
    if (IsDoneOffTurn()) return Status::idle;
    if (!yields_calculated) {
        for (auto* build : ordered()) build->CalculateYields();
        yields_calculated = true;
    }
    auto result = Status::idle;
    for (auto* build : ordered()) result = std::max(result, build->DoOffTurn(check));
    return result;
}

// Linux XP2 RVA 0x1fcf9f0
void CityManager::DoTurnActivate(Int priority, bool first, Random& gameplay) {
    if (first) {
        for (auto* build : ordered()) build->DoTurnActivate(priority, first, gameplay);
    }
}

// Linux XP2 RVA 0x1fcfa90
bool CityManager::DoTurn(Int priority) {
    for (auto* build : ordered()) build->DoTurn(priority);
    return true;
}

// Linux XP2 RVA 0x1fcfb20
void CityManager::DoTurnDeactivate(Int priority) {
    for (auto* build : ordered()) build->DoTurnDeactivate(priority);
}

// Linux XP2 RVA 0x1fd0a50
void CityEvaluationJob::ResetTurn() { updated = false; }

// Linux XP2 RVA 0x1fe6430
void CityEvaluationJob::MarkUpdated() { updated = true; }

// Linux XP2 RVA 0x1fd10a0
bool CityEvaluationJob::IsUpdated() const { return updated; }

// Linux XP2 RVA 0x1fd3bf0
void CityEvaluationJob::Execute(Id) {
    if (!plots) return;
    for (const auto& evaluate : *plots) evaluate();
    MarkUpdated();
}

// Linux XP2 RVA 0x1fd0a10
bool CityBuild::HasAnalyzedSurroundings() const {
    return done_off_turn && evaluation.IsUpdated();
}

// Linux XP2 RVA 0x1fd87c0
void CityBuild::CalculateYields() {
    if (!yields) throw std::logic_error("missing city AI yield binding");
    auto& rules = yields->rules;
    const auto count = rules.defs.yields.size();
    working_yields.assign(count, 0);
    all_yields.assign(count, 0);
    current_q8.resize(count);
    base_q8.resize(count);
    for (Id i = 0; i < count; ++i) {
        auto rate = yields->CalculateYield(i);
        current_q8[i] = rate.Value();
        rate.modifier.minimum_q8 = rate.modifier.maximum_q8 = 0;
        base_q8[i] = rate.Value();
    }
    const auto& record = city();
    const auto location = record.identity.location;
    const auto& plots = manager.roster.player.world.cities.plots;
    rules.map.IterateNeighbors(location.x, location.y, 3, [&](const Map::Plot* plot) {
        const bool working = plots.at(plot->index).working == record.key;
        for (Id i = 0; i < count; ++i) {
            auto amount = static_cast<Id>(rules.GetYield(*plot, i, record.key.owner, false));
            all_yields[i] = static_cast<Int>(all_yields[i] + amount);
            if (working) working_yields[i] = static_cast<Int>(working_yields[i] + amount);
        }
    });
    cached_units_q8 = units_q8;
}

// Linux XP2 RVA 0x1fd8cb0
Status CityBuild::DoOffTurn(CheckTime check) {
    if (done_off_turn) return Status::idle;
    if (!manager.tech_ready || !manager.policy_ready || !manager.diplomacy_ready) return Status::more;
    done_off_turn = true;
    run(Step::trade, *this);
    if (manager.submit) manager.submit(evaluation);
    else evaluation.Execute(0);
    return check();
}

// Linux XP2 RVA 0x1fe3a90
void Contract::FailContract() { progress = Progress::failed; }

// Linux XP2 RVA 0x1fe4b80
void Contract::CancelContract() { progress = Progress::cancelled; }

// Linux XP2 RVA 0x1fd7dd0
bool CityBuild::ReceiveContract(const Handle& contract) {
    if (!contract->validate(*this)) return false;
    contracts.push_back(contract);
    if (contract->value_q8 > default_value_q8 &&
        static_cast<Int>(static_cast<Id>(city_transfer::GetTurnCityFounded(city())) + 1) >=
            manager.operations.Turns().turn) city().queue.Clear();
    return true;
}

// Linux XP2 RVA 0x1fda930
void CityBuild::UpdateWorkingContract() {
    if (!working) return;
    if (!working->validate(*this)) {
        working->CancelContract();
    } else if (!working->update(*this)) {
        if (working->progress != Progress::completed) working->FailContract();
        working.reset();
        return;
    } else if (working->progress != Progress::cancelled) {
        return;
    }
    city().queue.PopFront();
    working.reset();
}

// Linux XP2 RVA 0x1fe4a90
bool CityBuild::IsUnderThreat() const { return threat >= 0; }

// Linux XP2 RVA 0x1fdf250
bool CityBuild::DefensiveBuildsOnly() const {
    return manager.war_footing || (IsUnderThreat() &&
        (manager.roster.player.world.state(city()).garrison_damage > 0 || under_attack));
}

// Linux XP2 RVA 0x1fdaa10
void CityBuild::CheckGrowth() {
    auto& record = city();
    auto& economic = manager.roster.player.world.cities.grants.economic;
    const Int rate = yields ? yields->GetYield(food) : record.city.GetFoodYield(record.growth, record.citizens);
    const bool favor = CityGrowth::GetFoodSurplus(record.city, rate, economic) < 256 &&
        CityGrowth::GetHousing(record.growth) > record.city.GetPopulation();
    CityCommandContext context{manager.roster.player.world, record, focus};
    if (favor == context.IsYieldFavored(food)) return;
    context.report_focus = manager.report;
    CityCommandManager commands{manager.operations.Turns(), purchase, context.world.paused, &context};
    CityCommand request;
    SetFocus::MakeRequest(commands.handlers, food, favor, request);
    commands.Start(request);
}

// Linux XP2 RVA 0x1fdb2e0
Int CityBuild::UnitValue(Int unit) const {
    if (units_q8.empty()) return invalid_value;
    return unit == -1 ? 0 : units_q8.at(unit);
}

// Linux XP2 RVA 0x1fdb5c0
Int CityBuild::ProjectValue(Int project) const {
    if (projects_q8.empty()) return invalid_value;
    return project == -1 ? 0 : projects_q8.at(project);
}

// Linux XP2 RVA 0x1fdb360
Int CityBuild::BuildingValue(Int building, const Map::Plot* site) const {
    if (building == -1) return 0;
    bool wonder = city().queue.effects.buildings->definitions[building].rules.wonder;
    if (!site) return wonder ? 0 : buildings_q8.at(building);
    if (wonder) {
        for (const auto& plot : plots) {
            if (plot.location == site->location) return plot.buildings_q8.at(building);
        }
    }
    return 0;
}

// Linux XP2 RVA 0x1fdb460
Int CityBuild::DistrictValue(Int district, const Map::Plot* site) const {
    if (district == -1) return 0;
    Int value = 0;
    for (const auto& plot : plots) {
        if (site) {
            if (plot.location == site->location) return plot.districts_q8.at(district);
        } else if (plot.location.IsValid() && !plot.districts_q8.empty()) {
            value = std::max(value, plot.districts_q8.at(district));
        }
    }
    return value;
}

// Linux XP2 RVA 0x1fdab40
void CityBuild::UpdateBuildQueueForThreat() {
    auto& queue = city().queue;
    auto replace = [&](ProductionItem item) {
        switch (item.kind) {
        case Kind::unit:
            return !queue.effects.units->definitions[item.index].combat || manager.units.at(item.index).bombard > 0;
        case Kind::building: return manager.buildings.at(item.index).defense == 0;
        case Kind::district: return !manager.district_hp.at(item.index).value_or(0);
        case Kind::project: return true;
        }
        return false;
    };
    bool reconsider = false;
    if (DefensiveBuildsOnly()) {
        if (working) {
            if (working->request && working->request->kind != Kind::project && replace(*working->request)) {
                working->CancelContract();
                reconsider = true;
            }
        } else if (queue.Front()) {
            reconsider = replace(queue.Front()->item);
        }
    }
    if (!queue.Front()) return;
    const auto item = queue.Front()->item;
    Int current = working ? working->value_q8 : 0;
    switch (item.kind) {
    case Kind::unit:
        current = std::max(current, UnitValue(item.index));
        if (!working && !manager.units.at(item.index).noncombat_pseudo_yield) return;
        break;
    case Kind::building:
        current = std::max(current, BuildingValue(item.index, nullptr));
        break;
    case Kind::district: {
        const auto& map = *manager.roster.player.world.cities.grants.game.map;
        current = std::max(current, DistrictValue(item.index, map.GetPlot(queue.GetZoningPlot(item.index))));
        break;
    }
    case Kind::project:
        current = std::max(current, ProjectValue(item.index));
        break;
    }
    const auto bias = static_cast<Int>(static_cast<Id>(manager.task_bias) << 8);
    const auto threshold = static_cast<Int>(static_cast<Id>(current) + std::max(current, bias));
    for (const auto& contract : contracts) {
        if (contract && contract->progress == Progress::accepted && contract->value_q8 >= threshold) {
            reconsider = true;
            break;
        }
    }
    if (!reconsider) {
        Int score = 0;
        (void)GetBestBuilding(score, true, false);
        if (score < threshold) {
            (void)GetBestUnit(score, true, true);
            if (score <= threshold) return;
        }
    }
    // War footing can cancel a contract, but clearing all orders also
    // requires this city to be threatened and damaged or under attack.
    if (!IsUnderThreat() || (manager.roster.player.world.state(city()).garrison_damage <= 0 && !under_attack))
        return;
    if (working) working->FailContract();
    queue.RemoveAll();
}

// Linux XP2 RVA 0x1fdb640
void CityBuild::CheckForThreat() {
    UpdateBuildQueueForThreat();
    if (!IsUnderThreat() || trees.at(5) != none || threat_event.empty()) return;
    const auto location = city().identity.location;
    auto* operation = manager.start_defense(initialization::MakeHash(threat_event.c_str()), location, true);
    if (!operation) return;
    operation->target = operation->rally = location;
    trees[5] = operation->tree;
    if (!manager.tree_exists(operation->tree)) return;
    manager.assign_defense(operation->tree, manager.city_value(city()).value_or(0), threat);
}

// Linux XP2 RVA 0x1fdd100
void CityBuild::DoTurnActivate(Int at_priority, bool first, Random& gameplay) {
    if (priority != at_priority) return;
    const auto& game = manager.roster.player.world.cities.grants.game;
    if (game.config.slots.at(city().key.owner).level == initialization::free_cities) {
        threat = manager.calculate_threat(*this);
        return;
    }
    if (first) {
        UpdateWorkingContract();
        const auto& power = city().turn.power;
        power_surplus_q8 = sub(power.GetFreePower(), power.GetRequiredPower());
        for (auto& tree : trees) {
            if (tree != none && !manager.tree_exists(tree)) tree = none;
        }
        run(Step::district_values, *this);
        threat = manager.calculate_threat(*this);
        run(Step::terrain, *this);
        run(Step::city_plots, *this);
        run(Step::food_curve, *this);
        run(Step::defenders, *this);
        run(Step::best_units, *this);
    }
    if (owner(manager).human) return;
    CheckGrowth();
    CheckForThreat();
    CheckForUnitOrBuilding();
    CheckForDistrict(gameplay);
    CheckForImprovement();
    CheckForWonder();
    if (!city().queue.Front()) QueueNextBuild();
}

// Linux XP2 RVA 0x1fde4e0
bool CityBuild::DoTurn(Int at_priority) {
    if (priority != at_priority) return true;
    if (!city().queue.Front()) QueueNextBuild();
    if (threat != -1) {
        Int unit = GetBestUnitToBuild(-1);
        if (!owner(manager).human) {
            while (unit != -1 && manager.economy.TryPurchaseUnit(manager, &city(), unit, 0))
                unit = GetBestUnitToBuild(-1);
        }
    }
    return true;
}

// Linux XP2 RVA 0x1fde5b0
void CityBuild::DoTurnDeactivate(Int) {}

// Linux XP2 RVA 0x1fd9e00
Int CityBuild::GetBestBuilding(Int& value, bool production, bool defense) const {
    if (buildings_q8.empty()) return -1;
    const auto& record = city();
    Int best = -1;
    value = invalid_value;
    for (Int i = 0; static_cast<Id>(i) < manager.buildings.size(); ++i) {
        if (record.queue.NumEntries({Kind::building, i}) > 0) continue;
        const auto& row = manager.buildings[i];
        if (defense && row.defense <= 0 && row.outer_defense <= 0) continue;
        ConstructionResults result;
        bool allowed = record.queue.CanConstruct(i, result);
        if (production && (!allowed || row.must_purchase)) continue;
        Int score = buildings_q8.at(i);
        if (row.wonder_preference == -1) {
            score >>= 1;
        } else {
            if (row.must_purchase && row.purchase_with_faith) {
                auto& grants = manager.roster.player.world.cities.grants;
                const religion::FaithCity local{id};
                const religion::FaithInputs in{.world = grants.faith, .cities = {&local, 1}};
                if (manager.roster.grants.religion.CanAffordBuilding(id, i, in, grants.faith_effects))
                    score = static_cast<Int>(static_cast<Id>(score) * 5);
            }
            if (row.wonder_preference == 1) score = static_cast<Int>(static_cast<Id>(score) * 2);
        }
        if (!result.missing_building && result.district == -1 && score > value) {
            value = score;
            best = i;
        }
    }
    return best;
}

// Linux XP2 RVA 0x1fda0f0
Int CityBuild::GetBestProject(Int& value) const {
    if (projects_q8.empty()) return -1;
    Int best = -1;
    value = invalid_value;
    for (Int i = 0; static_cast<Id>(i) < projects_q8.size(); ++i) {
        if (city().queue.GetCurrentProduction(Kind::project) != i && projects_q8[i] > value) {
            value = projects_q8[i];
            best = i;
        }
    }
    return best;
}

// Linux XP2 RVA 0x1fda1f0
Int CityBuild::GetBestUnit(Int& value, bool production, bool defense) const {
    if (units_q8.empty()) return -1;
    const auto& queue = city().queue;
    Int best = -1;
    value = invalid_value;
    for (Int i = 0; static_cast<Id>(i) < manager.units.size(); ++i) {
        const auto& row = manager.units[i];
        if (row.founder || row.charges > 0) continue;
        if (production && (!queue.CanTrain(i, 0, false) || row.must_purchase)) continue;
        if (defense && (!queue.effects.units->definitions[i].combat || !row.promotion_class || row.recon))
            continue;
        if (units_q8.at(i) > value) {
            value = units_q8[i];
            best = i;
        }
    }
    return best;
}

// Linux XP2 RVA 0x1fda700
Int CityBuild::GetBestUnitToBuild(Int domain) const {
    const auto& queue = city().queue;
    Int first = -1, everyone = 0, enemies = 0;
    for (const auto& row : efficiencies) {
        if (!row.can_build || !queue.CanTrain(row.unit, 0, false)) continue;
        if (manager.units.at(row.unit).must_purchase) continue;
        if (domain != -1 && queue.effects.units->definitions[row.unit].domain != domain) continue;
        if (row.everyone_q8 < everyone || row.enemies_q8 < enemies) break;
        // The weight-one vector always returns element zero. Later rows
        // still run their eligibility checks, even when scores tie.
        if (first == -1) first = row.unit;
        everyone = row.everyone_q8;
        enemies = row.enemies_q8;
    }
    return first;
}

// Linux XP2 RVA 0x2855d50
Int GetBestFormationFor(const CityBuildQueue& queue, Int unit) {
    if (queue.CanTrain(unit, 2, false)) return 2;
    return queue.CanTrain(unit, 1, false) ? 1 : 0;
}

// Linux XP2 RVA 0x1fda3c0
bool CityBuild::BuildBuilding(Int building, Int value, PlotCoord location) {
    auto& record = city();
    if (record.buildings.HasBuilding(building) && !record.buildings.IsPillaged(building)) return false;
    if (!record.queue.CanConstruct(building, -1)) return false;
    BuildRequest request;
    manager.operations.build.MakeBuilding(building, request);
    if (location.IsValid() && request.parameters) {
        const auto& map = *manager.roster.player.world.cities.grants.game.map;
        request.parameters->plot = map.GetPlotIndex(location);
    }
    return start(*this, request, value);
}

// Linux XP2 RVA 0x1fda530
bool CityBuild::BuildUnit(Int unit, Int value) {
    if (!city().queue.CanTrain(unit, 0, false)) return false;
    BuildRequest request;
    manager.operations.build.MakeUnit(unit, GetBestFormationFor(city().queue, unit), request);
    return start(*this, request, value);
}

// Linux XP2 RVA 0x1fda630
bool CityBuild::BuildProject(Int project, Int value) {
    if (!city().queue.CanAdvance(project, false)) return false;
    BuildRequest request;
    manager.operations.build.MakeProject(project, request);
    return start(*this, request, value);
}

// Linux XP2 RVA 0x1fd9590
void CityBuild::QueueNextBuild() {
    auto& queue = city().queue;
    if (owner(manager).human || queue.Front()) return;
    working.reset();
    for (auto& contract : contracts) {
        if (!contract || contract->progress != Progress::accepted || !contract->validate(*this)) {
            contract.reset();
            continue;
        }
        contract->update(*this);
        if (!working || contract->value_q8 > working->value_q8) working = contract;
    }
    std::erase(contracts, nullptr);
    const bool defense = manager.war_footing || (IsUnderThreat() &&
        (manager.roster.player.world.state(city()).garrison_damage != 0 || under_attack));
    Int bv = 0, pv = 0, uv = 0;
    const Int building = GetBestBuilding(bv, true, defense);
    const Int project = defense ? -1 : GetBestProject(pv);
    const Int unit = GetBestUnit(uv, true, defense);
    // XP2 compares a contract against the unit and project only.
    if (working && working->value_q8 >= sub(uv, 256) && working->value_q8 >= pv &&
        working->execute(*this)) return;
    working.reset();
    if (building != -1 && bv >= uv && bv >= pv) {
        if (BuildBuilding(building, bv)) return;
    } else if (unit != -1 && uv >= pv) {
        if (BuildUnit(unit, uv)) return;
    } else if (project != -1 && BuildProject(project, pv)) {
        return;
    }
    const Int fallback = GetBestUnitToBuild(-1);
    if (fallback != -1 && owner(manager).major) {
        BuildRequest request;
        manager.operations.build.MakeUnit(fallback, GetBestFormationFor(queue, fallback), request);
        manager.operations.Add(queue, request, BuildInsertMode::back);
    }
}

namespace {
template<class Catalog>
void missing(Trigger& trigger, const Catalog& catalog) {
    const auto& def = catalog.definitions[trigger.item->index];
    if (def.technology != -1 && (!catalog.has_tech || !catalog.has_tech(def.technology)))
        trigger.technology = def.technology;
    if (def.civic != -1 && (!catalog.has_civic || !catalog.has_civic(def.civic)))
        trigger.civic = def.civic;
}

void trigger_tree(CityBuild& build, const std::string& event, Id slot, const Trigger& trigger) {
    auto& manager = build.manager;
    const auto tree = manager.create_tree(build, event, build.priority);
    if (tree == none) return;
    build.trees.at(slot) = tree;
    manager.assign_trigger(tree, trigger);
}

} // namespace

// Linux XP2 RVA 0x1fdbe10
void CityBuild::CheckForUnitOrBuilding() {
    if (trees.at(1) != none || production_event.empty()) return;
    Int bv = 0, uv = 0;
    const auto building = GetBestBuilding(bv, false, false);
    const auto unit = GetBestUnit(uv, false, true);
    auto& queue = city().queue;
    if (building != -1 && bv >= uv) {
        Trigger trigger{ProductionItem{Kind::building, building}};
        missing(trigger, *queue.effects.buildings);
        trigger_tree(*this, production_event, 1, trigger);
    } else if (unit != -1) {
        Trigger trigger{ProductionItem{Kind::unit, unit}};
        missing(trigger, *queue.effects.units);
        trigger_tree(*this, production_event, 1, trigger);
    }
}

// Linux XP2 RVA 0x1fdd0c0
bool CityBuild::IsValidReservation(const Reservation& reservation) const {
    const auto* control = manager.roster.manager.ai_control;
    return reservation.controller != none && control && control->Find(reservation.controller);
}

// Linux XP2 RVA 0x1fdc450
Int CityBuild::GetBestDistrict(PlotCoord& location, Random& gameplay) const {
    Int best = -1, value = invalid_value;
    for (const auto& plot : plots) {
        if (!plot.can_build_district || (!plot.owned && !plot.can_purchase)) continue;
        Int reserved = IsValidReservation(plot.reservation) ? plot.reservation.value_q8 : invalid_value;
        for (Int i = 0; static_cast<Id>(i) < plot.districts_q8.size(); ++i) {
            auto score = plot.districts_q8[i];
            if (score <= reserved || score < value) continue;
            if (score == value && !gameplay.Get(2)) continue;
            value = score;
            location = plot.location;
            best = i;
        }
    }
    return best;
}

// Linux XP2 RVA 0x1fdc1b0
void CityBuild::CheckForDistrict(Random& gameplay) {
    if (trees.at(2) != none || district_event.empty()) return;
    PlotCoord location = initialization::invalid;
    const Int district = GetBestDistrict(location, gameplay);
    if (district == -1) return;
    Trigger trigger{ProductionItem{Kind::district, district}};
    const auto& catalog = *city().queue.effects.districts;
    missing(trigger, catalog.player);
    trigger.plot = catalog.world.map.GetPlot(location);
    trigger_tree(*this, district_event, 2, trigger);
}

// Linux XP2 RVA 0x1fe4ff0
Int CityBuild::GetBestImprovementToMake() const { return best_improvement; }

// Linux XP2 RVA 0x1fdc860
const Map::Plot* CityBuild::GetBestLocationFor(Int improvement, Int resource, bool check_resource) const {
    if (improvement == -1) return nullptr;
    const auto& map = *manager.roster.player.world.cities.grants.game.map;
    PlotCoord best = initialization::invalid;
    Int value = 0;
    for (const auto& plot : plots) {
        if (!plot.location.IsValid() || IsValidReservation(plot.reservation) ||
            !plot.owned || !plot.can_improve) continue;
        auto score = plot.improvements_q8.at(improvement);
        if (score <= invalid_value || (resource != -1 && resource != plot.resource) ||
            (best.IsValid() && score <= value)) continue;
        if (check_resource && (plot.resource == -1 ||
            !manager.can_improve(map.GetPlot(plot.location), improvement, city().key.owner, false))) continue;
        best = plot.location;
        value = score;
    }
    return best.IsValid() ? map.GetPlot(best) : nullptr;
}

// Linux XP2 RVA 0x1fdca40
Int CityBuild::ImprovementValue(Int improvement, const Map::Plot* site) const {
    Int best = invalid_value;
    if (improvement == -1) return best;
    for (const auto& plot : plots) {
        if (site) {
            if (plot.location == site->location) return plot.improvements_q8.at(improvement);
        } else if (plot.location.IsValid() && !plot.improvements_q8.empty() && plot.owned &&
                   !IsValidReservation(plot.reservation)) {
            best = std::max(best, plot.improvements_q8.at(improvement));
        }
    }
    return best;
}

// Linux XP2 RVA 0x1fdc610
void CityBuild::CheckForImprovement() {
    if (trees.at(3) != none || improvement_event.empty()) return;
    const auto improvement = GetBestImprovementToMake();
    const auto* site = GetBestLocationFor(improvement, -1, false);
    if (improvement == -1 || !site || ImprovementValue(improvement, site) <= 0) return;
    Trigger trigger{};
    trigger.improvement = improvement;
    trigger.plot = site;
    trigger_tree(*this, improvement_event, 3, trigger);
}

// Linux XP2 RVA 0x1fdcbe0
void CityBuild::CheckForWonder() {
    if (trees.at(4) != none || wonder_event.empty()) return;
    Int best = -1, value = 0;
    PlotCoord location = initialization::invalid;
    const auto& catalog = *city().queue.effects.buildings;
    for (Int i = 0; static_cast<Id>(i) < manager.buildings.size(); ++i) {
        if (!catalog.definitions[i].rules.wonder) continue;
        Int score = invalid_value;
        PlotCoord candidate = initialization::invalid;
        for (const auto& plot : plots) {
            if (plot.buildings_q8.empty() || plot.buildings_q8.at(i) <= score || !plot.owned ||
                !plot.can_place_building || IsValidReservation(plot.reservation)) continue;
            candidate = plot.location;
            score = plot.buildings_q8[i];
        }
        if (score < value) continue;
        const auto preference = manager.buildings[i].wonder_preference;
        if (preference != 1 && (preference == -1 || score <= value || manager.anyone_building(i, true)))
            continue;
        location = candidate;
        best = i;
        value = score;
    }
    if (best == -1) return;
    Trigger trigger{ProductionItem{Kind::building, best}};
    trigger.plot = manager.roster.player.world.cities.grants.game.map->GetPlot(location);
    trigger.wonder_value = value >> 8;
    missing(trigger, catalog);
    trigger_tree(*this, wonder_event, 4, trigger);
}

// Linux XP2 RVA 0x20a4af0
bool EconomicAI::TryPurchaseUnit(CityManager& manager, const Record* limit, Int unit, Int formation) {
    auto& military = savings_q8.at(1);
    auto& general = savings_q8.at(0);
    for (auto* build : manager.ordered()) {
        if (limit && &build->city() != limit) continue;
        const auto* purchase = build->purchase;
        if (!purchase) throw std::logic_error("missing AI city purchase binding");
        const auto quote = purchase->GetUnitPurchaseCost(PurchaseYield::gold, unit, formation);
        Int cost = static_cast<Int>(static_cast<Id>(quote) << 8);
        bool threat = build->IsUnderThreat();
        if (cost < 0) continue;
        const Int combined = static_cast<Int>(static_cast<Id>(military) + general);
        const Int twice = static_cast<Int>(static_cast<Id>(cost) * 2);
        if (!(combined > cost && (military > cost / 2 || general > twice)) &&
            !(threat && balance_q8 >= cost)) continue;
        CityCommandManager commands{manager.operations.Turns(), purchase, manager.roster.player.world.paused};
        PurchaseRequest request;
        if (!commands.MakeUnit(unit, formation, purchase->center, PurchaseYield::gold, request) ||
            !commands.CanStart(request)) continue;
        commands.Start(request);
        if (threat) {
            for (auto& saved : savings_q8) {
                auto amount = std::min(cost, saved);
                cost = sub(cost, amount);
                saved = sub(saved, amount);
                balance_q8 = sub(balance_q8, amount);
                if (cost <= 0) break;
            }
        } else {
            general = sub(general, std::max(0, sub(cost, military)));
            military = std::max(0, sub(military, cost));
        }
        balance_q8 = sub(balance_q8, cost);
        return true;
    }
    return false;
}

} // namespace c6::ai_cities

#if 0 // XP2 scaffold
// GameCore::AI::CityBuild
// XP2 pending 0x1fd5c70
c6::ai_cities::CityBuild::CityBuild() {
    throw "TODO: reconstruct 0x1fd5c70";
}
// XP2 pending 0x1fd6e80
c6::ai_cities::CityBuild::~CityBuild() {
    throw "TODO: reconstruct 0x1fd6e80";
}
// XP2 pending 0x1fd74c0
void c6::ai_cities::CityBuild::Initialize(GameCore::City::Instance * pCity, bool bIsPreUnserialize) {
    throw "TODO: reconstruct 0x1fd74c0";
}
// XP2 pending 0x1fd80b0
void c6::ai_cities::CityBuild::InitializeLists() {
    throw "TODO: reconstruct 0x1fd80b0";
}
// XP2 pending 0x1fd81c0
void c6::ai_cities::CityBuild::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    throw "TODO: reconstruct 0x1fd81c0";
}
// XP2 pending 0x1fd8240
void c6::ai_cities::CityBuild::InitializePostLoad() {
    throw "TODO: reconstruct 0x1fd8240";
}
// XP2 pending 0x1fd82b0
GameCore::Player::ComponentID c6::ai_cities::CityBuild::GetComponentID() const {
    throw "TODO: reconstruct 0x1fd82b0";
}
// XP2 pending 0x1fd82e0
void c6::ai_cities::CityBuild::DoFoundCity() {
    throw "TODO: reconstruct 0x1fd82e0";
}
// XP2 pending 0x1fd8a70
GameCore::FixedPoint c6::ai_cities::CityBuild::YieldAdvantage(GameCore::YieldTypes yield, bool fullPotential) const {
    throw "TODO: reconstruct 0x1fd8a70";
}
// XP2 pending 0x1fde5f0
const GameCore::Map::Plot::Instance * c6::ai_cities::CityBuild::GetBestLocationFor(GameCore::BuildingTypes building, GameCore::PlotCoord * districtLocation, GameCore::FixedPoint * currentValue) const {
    throw "TODO: reconstruct 0x1fde5f0";
}
// XP2 pending 0x1fde8c0
const GameCore::Map::Plot::Instance * c6::ai_cities::CityBuild::GetBestLocationFor(GameCore::DistrictTypes district, bool mustBeClear) const {
    throw "TODO: reconstruct 0x1fde8c0";
}
// XP2 pending 0x1fdead0
GameCore::FixedPoint c6::ai_cities::CityBuild::OddsOfBuilding(GameCore::BuildingTypes building, int numTurns) const {
    throw "TODO: reconstruct 0x1fdead0";
}
// XP2 pending 0x1fdebb0
GameCore::FixedPoint c6::ai_cities::CityBuild::OddsOfBuilding(GameCore::UnitTypes unit, int numTurns) const {
    throw "TODO: reconstruct 0x1fdebb0";
}
// XP2 pending 0x1fded00
GameCore::FixedPoint c6::ai_cities::CityBuild::CachedPresentValueOf(GameCore::UnitTypes unit) const {
    throw "TODO: reconstruct 0x1fded00";
}
// XP2 pending 0x1fded80
int c6::ai_cities::CityBuild::NumUnimprovedResources(GameCore::ResourceTypes resource) const {
    throw "TODO: reconstruct 0x1fded80";
}
// XP2 pending 0x1fdeda0
bool c6::ai_cities::CityBuild::HasFeature(GameCore::FeatureTypes feature, bool mayHaveDistrict, bool mayHaveImprovement) const {
    throw "TODO: reconstruct 0x1fdeda0";
}
// XP2 pending 0x1fdee30
bool c6::ai_cities::CityBuild::CanBuildUnit(GameCore::UnitTypes unit) const {
    throw "TODO: reconstruct 0x1fdee30";
}
// XP2 pending 0x1fdee50
bool c6::ai_cities::CityBuild::BuildDistrict(GameCore::DistrictTypes district, GameCore::FixedPoint presentValue, GameCore::PlotCoord loc) {
    throw "TODO: reconstruct 0x1fdee50";
}
// XP2 pending 0x1fdf060
int c6::ai_cities::CityBuild::EstimateTurnsToBuild(GameCore::UnitTypes unit, bool includeCurrentBuild) const {
    throw "TODO: reconstruct 0x1fdf060";
}
// XP2 pending 0x1fdf0f0
int c6::ai_cities::CityBuild::EstimateTurnsToBuild(GameCore::BuildingTypes building, bool includeCurrentBuild) const {
    throw "TODO: reconstruct 0x1fdf0f0";
}
// XP2 pending 0x1fdf190
bool c6::ai_cities::CityBuild::GetNextFoodBoundary(int startTurn, int & nextBoundary, int & population, GameCore::FixedPoint & foodLoss) const {
    throw "TODO: reconstruct 0x1fdf190";
}
// XP2 pending 0x21d52e0
int c6::ai_cities::CityBuild::GetCityThreat() const {
    throw "TODO: reconstruct 0x21d52e0";
}
// XP2 pending 0x1fdf2d0
GameCore::ImprovementTypes c6::ai_cities::CityBuild::GetBestImprovementFor(const GameCore::PlotCoord & plot, const GameCore::Unit::Instance * builder, bool canBuildNow) const {
    throw "TODO: reconstruct 0x1fdf2d0";
}
// XP2 pending 0x20a8e40
const GameCore::PlotCoord & c6::ai_cities::CityBuild::GetBestPlotToBuy() const {
    throw "TODO: reconstruct 0x20a8e40";
}
// XP2 pending 0x20039b0
const GameCore::AI::Trade::City & c6::ai_cities::CityBuild::GetTrade() const {
    throw "TODO: reconstruct 0x20039b0";
}
// XP2 pending 0x1fdf520
bool c6::ai_cities::CityBuild::IsReserved(const GameCore::PlotCoord & location) const {
    throw "TODO: reconstruct 0x1fdf520";
}
// XP2 pending 0x1fdf600
int c6::ai_cities::CityBuild::TryReservePlot(const GameCore::PlotCoord & location, GameCore::IDType controller, GameCore::FixedPoint value, uint tag) {
    throw "TODO: reconstruct 0x1fdf600";
}
// XP2 pending 0x1fdf810
GameCore::PlotCoord c6::ai_cities::CityBuild::GetReservedPlot(GameCore::IDType controller, uint tag) const {
    throw "TODO: reconstruct 0x1fdf810";
}
// XP2 pending 0x1fdf8b0
void c6::ai_cities::CityBuild::ReleaseReservation(int curHold, GameCore::IDType controller) {
    throw "TODO: reconstruct 0x1fdf8b0";
}
// XP2 pending 0x1fdf910
void c6::ai_cities::CityBuild::GetBestImprovements(int numBestImprovements, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & buildUnitHash, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & unitStartingIndex, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & locations, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & improvementHashes, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const {
    throw "TODO: reconstruct 0x1fdf910";
}
// XP2 pending 0x1fdfed0
void c6::ai_cities::CityBuild::GetBestQueueItems(uint numItems, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & itemHashes, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const {
    throw "TODO: reconstruct 0x1fdfed0";
}
// XP2 pending 0x1fe0830
bool c6::ai_cities::CityBuild::DesiresGarrison(const GameCore::Unit::Instance * unit) const {
    throw "TODO: reconstruct 0x1fe0830";
}
// XP2 pending 0x214f1e0
int c6::ai_cities::CityBuild::DefendersNeeded() const {
    throw "TODO: reconstruct 0x214f1e0";
}
// XP2 pending 0x1fe08f0
void c6::ai_cities::CityBuild::AssignDefender(GameCore::Unit::Instance * defender) {
    throw "TODO: reconstruct 0x1fe08f0";
}
// XP2 pending 0x20ddce0
GameCore::FixedPoint c6::ai_cities::CityBuild::GetCityPseudoYield(GameCore::PseudoYieldTypes yield) const {
    throw "TODO: reconstruct 0x20ddce0";
}
// XP2 pending 0x2b146c0
void c6::ai_cities::CityBuild::CacheCityPseudoYield(GameCore::FixedPoint amount, GameCore::PseudoYieldTypes yield) {
    throw "TODO: reconstruct 0x2b146c0";
}
// XP2 pending 0x20ddd60
GameCore::FixedPoint c6::ai_cities::CityBuild::GetCityYield(GameCore::YieldTypes yield) const {
    throw "TODO: reconstruct 0x20ddd60";
}
// XP2 pending 0x21d68c0
GameCore::FixedPoint c6::ai_cities::CityBuild::GetCityBaseYield(GameCore::YieldTypes yield) const {
    throw "TODO: reconstruct 0x21d68c0";
}
// XP2 pending 0x1fe0940
GameCore::FixedPoint c6::ai_cities::CityBuild::BestExpectedYieldFor(GameCore::BuildingTypes building) const {
    throw "TODO: reconstruct 0x1fe0940";
}
// XP2 pending 0x1fe09a0
GameCore::FixedPoint c6::ai_cities::CityBuild::BestExpectedYieldFor(GameCore::DistrictTypes district, GameCore::PlotCoord & location) const {
    throw "TODO: reconstruct 0x1fe09a0";
}
// XP2 pending 0x200dce0
const GameCore::City::Instance * c6::ai_cities::CityBuild::GetCity() const {
    throw "TODO: reconstruct 0x200dce0";
}
// XP2 pending 0x200dc70
GameCore::City::Instance * c6::ai_cities::CityBuild::GetCity() {
    throw "TODO: reconstruct 0x200dc70";
}
// XP2 pending 0x1fe23b0
const GameCore::AI::CityPlanner * c6::ai_cities::CityBuild::GetCityPlanner() const {
    throw "TODO: reconstruct 0x1fe23b0";
}
// XP2 pending 0x1fd1090
FAutoArchive & c6::ai_cities::CityBuild::GetAutoArchive() {
    throw "TODO: reconstruct 0x1fd1090";
}
// XP2 pending 0x1fda8f0
void c6::ai_cities::CityBuild::PostAutoArchiveCreate() {
    throw "TODO: reconstruct 0x1fda8f0";
}
// XP2 pending 0x1fd7b60
void c6::ai_cities::CityBuild::InitializeArchive() {
    throw "TODO: reconstruct 0x1fd7b60";
}
// XP2 pending 0x1fd7bc0
void c6::ai_cities::CityBuild::InitializePlotAnalyzers() {
    throw "TODO: reconstruct 0x1fd7bc0";
}
// XP2 pending 0x1fe0a80
void c6::ai_cities::CityBuild::Init(int numFlavors) {
    throw "TODO: reconstruct 0x1fe0a80";
}
// XP2 pending 0x1fdb870
void c6::ai_cities::CityBuild::CalculateDefendersNeeded() {
    throw "TODO: reconstruct 0x1fdb870";
}
// XP2 pending 0x1fd8e00
void c6::ai_cities::CityBuild::AnalyzeTerrain() {
    throw "TODO: reconstruct 0x1fd8e00";
}
// XP2 pending 0x1fdda00
void c6::ai_cities::CityBuild::CalculateDistrictValues() {
    throw "TODO: reconstruct 0x1fdda00";
}
// XP2 pending 0x1fddef0
void c6::ai_cities::CityBuild::AnalyzeCityPlots() {
    throw "TODO: reconstruct 0x1fddef0";
}
// XP2 pending 0x1fde140
void c6::ai_cities::CityBuild::CalculateFoodCurve() {
    throw "TODO: reconstruct 0x1fde140";
}
// XP2 pending 0x1fd7ec0
void c6::ai_cities::CityBuild::ReconsiderDistrictConstruction(GameCore::DistrictTypes district) {
    throw "TODO: reconstruct 0x1fd7ec0";
}
// XP2 pending 0x1fd7f60
void c6::ai_cities::CityBuild::ReconsiderWonderConstruction(GameCore::City::Instance * city, GameCore::BuildingTypes building) {
    throw "TODO: reconstruct 0x1fd7f60";
}
// XP2 pending 0x1fdd340
GameCore::AI::Control::ControlPriority c6::ai_cities::CityBuild::CalculateIsUnderThreat() {
    throw "TODO: reconstruct 0x1fdd340";
}
// XP2 pending 0x1fd3360
void c6::ai_cities::CityBuild::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x1fd3360";
}
// XP2 pending 0x1fd2fb0
void c6::ai_cities::CityBuild::Write(Serialization::OStream & stream) const {
    throw "TODO: reconstruct 0x1fd2fb0";
}
// XP2 pending 0x1fd9060
void c6::ai_cities::CityBuild::LogAnalyzedPlots() {
    throw "TODO: reconstruct 0x1fd9060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityEvaluationJob
// XP2 pending 0x1fe6ae0
c6::ai_cities::CityEvaluationJob::~CityEvaluationJob() {
    throw "TODO: reconstruct 0x1fe6ae0";
}
// XP2 pending 0x1fd3bb0
c6::ai_cities::CityEvaluationJob::CityEvaluationJob() {
    throw "TODO: reconstruct 0x1fd3bb0";
}
// XP2 pending 0x1fd3be0
void c6::ai_cities::CityEvaluationJob::Initialize(Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1, 0> > & evaluations) {
    throw "TODO: reconstruct 0x1fd3be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityManager
// XP2 pending 0x1fcf640
c6::ai_cities::CityManager::CityManager(GameCore::Player::Instance * pkPlayer) {
    throw "TODO: reconstruct 0x1fcf640";
}
// XP2 pending 0x1fcf700
c6::ai_cities::CityManager::~CityManager() {
    throw "TODO: reconstruct 0x1fcf700";
}
// XP2 pending 0x1fcfe00
void c6::ai_cities::CityManager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    throw "TODO: reconstruct 0x1fcfe00";
}
// XP2 pending 0x1fcfe90
void c6::ai_cities::CityManager::Uninitialize() {
    throw "TODO: reconstruct 0x1fcfe90";
}
// XP2 pending 0x1fd0700
bool c6::ai_cities::CityManager::IsInitialized() const {
    throw "TODO: reconstruct 0x1fd0700";
}
// XP2 pending 0x1fcff20
GameCore::AI::CityBuild * c6::ai_cities::CityManager::Create() {
    throw "TODO: reconstruct 0x1fcff20";
}
// XP2 pending 0x1fcff70
GameCore::AI::CityBuild * c6::ai_cities::CityManager::Find(GameCore::IDType id) {
    throw "TODO: reconstruct 0x1fcff70";
}
// XP2 pending 0x1fcff80
void c6::ai_cities::CityManager::Destroy(GameCore::AI::CityBuild * ai) {
    throw "TODO: reconstruct 0x1fcff80";
}
// XP2 pending 0x1fcf5a0
void c6::ai_cities::CityManager::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x1fcf5a0";
}
// XP2 pending 0x1fcf530
void c6::ai_cities::CityManager::Write(Serialization::OStream & stream) const {
    throw "TODO: reconstruct 0x1fcf530";
}
// XP2 pending 0x1fd0030
FAutoArchive * c6::ai_cities::CityManager::CreateCityBuildAi(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    throw "TODO: reconstruct 0x1fd0030";
}
// XP2 pending 0x1fd00c0
bool c6::ai_cities::CityManager::DestroyCityBuildAi(FAutoArchiveHeader & destroyArchive) {
    throw "TODO: reconstruct 0x1fd00c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Control::Contract
// XP2 pending 0x2018960
c6::ai_cities::Contract::~Contract() {
    throw "TODO: reconstruct 0x2018960";
}
// XP2 pending 0x2018ac0
c6::ai_cities::Contract::~Contract() {
    throw "TODO: reconstruct 0x2018ac0";
}
// XP2 pending 0x200dbd0
void c6::ai_cities::Contract::InitializePostLoad() {
    throw "TODO: reconstruct 0x200dbd0";
}
// XP2 pending 0x200f460
bool c6::ai_cities::Contract::Execute<GameCore::AI::CityBuild>(GameCore::AI::CityBuild & controller) {
    throw "TODO: reconstruct 0x200f460";
}
// XP2 pending 0x200e970
bool c6::ai_cities::Contract::Execute<GameCore::AI::CultureAi>(GameCore::AI::CultureAi & controller) {
    throw "TODO: reconstruct 0x200e970";
}
// XP2 pending 0x200e980
bool c6::ai_cities::Contract::Execute<GameCore::AI::Diplomatic>(GameCore::AI::Diplomatic & controller) {
    throw "TODO: reconstruct 0x200e980";
}
// XP2 pending 0x200f470
bool c6::ai_cities::Contract::Execute<GameCore::AI::Economic>(GameCore::AI::Economic & controller) {
    throw "TODO: reconstruct 0x200f470";
}
// XP2 pending 0x200f480
bool c6::ai_cities::Contract::Execute<GameCore::AI::Religious>(GameCore::AI::Religious & controller) {
    throw "TODO: reconstruct 0x200f480";
}
// XP2 pending 0x200e990
bool c6::ai_cities::Contract::Execute<GameCore::AI::Research>(GameCore::AI::Research & controller) {
    throw "TODO: reconstruct 0x200e990";
}
// XP2 pending 0x200e6c0
bool c6::ai_cities::Contract::Execute(GameCore::AI::CityBuild & controller) {
    throw "TODO: reconstruct 0x200e6c0";
}
// XP2 pending 0x200e5c0
bool c6::ai_cities::Contract::Execute(GameCore::AI::CultureAi & controller) {
    throw "TODO: reconstruct 0x200e5c0";
}
// XP2 pending 0x200e5d0
bool c6::ai_cities::Contract::Execute(GameCore::AI::Diplomatic & controller) {
    throw "TODO: reconstruct 0x200e5d0";
}
// XP2 pending 0x200e6d0
bool c6::ai_cities::Contract::Execute(GameCore::AI::Economic & controller) {
    throw "TODO: reconstruct 0x200e6d0";
}
// XP2 pending 0x200e6e0
bool c6::ai_cities::Contract::Execute(GameCore::AI::Religious & controller) {
    throw "TODO: reconstruct 0x200e6e0";
}
// XP2 pending 0x200e5e0
bool c6::ai_cities::Contract::Execute(GameCore::AI::Research & controller) {
    throw "TODO: reconstruct 0x200e5e0";
}
// XP2 pending 0x200f490
bool c6::ai_cities::Contract::Update<GameCore::AI::CityBuild>(const GameCore::AI::CityBuild & controller) {
    throw "TODO: reconstruct 0x200f490";
}
// XP2 pending 0x200e9a0
bool c6::ai_cities::Contract::Update<GameCore::AI::CultureAi>(const GameCore::AI::CultureAi & controller) {
    throw "TODO: reconstruct 0x200e9a0";
}
// XP2 pending 0x200e9b0
bool c6::ai_cities::Contract::Update<GameCore::AI::Diplomatic>(const GameCore::AI::Diplomatic & controller) {
    throw "TODO: reconstruct 0x200e9b0";
}
// XP2 pending 0x200f4a0
bool c6::ai_cities::Contract::Update<GameCore::AI::Economic>(const GameCore::AI::Economic & controller) {
    throw "TODO: reconstruct 0x200f4a0";
}
// XP2 pending 0x200f4b0
bool c6::ai_cities::Contract::Update<GameCore::AI::Religious>(const GameCore::AI::Religious & controller) {
    throw "TODO: reconstruct 0x200f4b0";
}
// XP2 pending 0x200e9c0
bool c6::ai_cities::Contract::Update<GameCore::AI::Research>(const GameCore::AI::Research & controller) {
    throw "TODO: reconstruct 0x200e9c0";
}
// XP2 pending 0x200e6f0
bool c6::ai_cities::Contract::Update(const GameCore::AI::CityBuild & controller) {
    throw "TODO: reconstruct 0x200e6f0";
}
// XP2 pending 0x200e5f0
bool c6::ai_cities::Contract::Update(const GameCore::AI::CultureAi & controller) {
    throw "TODO: reconstruct 0x200e5f0";
}
// XP2 pending 0x200e600
bool c6::ai_cities::Contract::Update(const GameCore::AI::Diplomatic & controller) {
    throw "TODO: reconstruct 0x200e600";
}
// XP2 pending 0x200e700
bool c6::ai_cities::Contract::Update(const GameCore::AI::Economic & controller) {
    throw "TODO: reconstruct 0x200e700";
}
// XP2 pending 0x200e710
bool c6::ai_cities::Contract::Update(const GameCore::AI::Religious & controller) {
    throw "TODO: reconstruct 0x200e710";
}
// XP2 pending 0x200e610
bool c6::ai_cities::Contract::Update(const GameCore::AI::Research & controller) {
    throw "TODO: reconstruct 0x200e610";
}
// XP2 pending 0x200f4c0
bool c6::ai_cities::Contract::Validate<GameCore::AI::CityBuild>(const GameCore::AI::CityBuild & controller) const {
    throw "TODO: reconstruct 0x200f4c0";
}
// XP2 pending 0x200e9d0
bool c6::ai_cities::Contract::Validate<GameCore::AI::CultureAi>(const GameCore::AI::CultureAi & controller) const {
    throw "TODO: reconstruct 0x200e9d0";
}
// XP2 pending 0x200e9e0
bool c6::ai_cities::Contract::Validate<GameCore::AI::Diplomatic>(const GameCore::AI::Diplomatic & controller) const {
    throw "TODO: reconstruct 0x200e9e0";
}
// XP2 pending 0x200f4d0
bool c6::ai_cities::Contract::Validate<GameCore::AI::Economic>(const GameCore::AI::Economic & controller) const {
    throw "TODO: reconstruct 0x200f4d0";
}
// XP2 pending 0x200f4e0
bool c6::ai_cities::Contract::Validate<GameCore::AI::Religious>(const GameCore::AI::Religious & controller) const {
    throw "TODO: reconstruct 0x200f4e0";
}
// XP2 pending 0x200e9f0
bool c6::ai_cities::Contract::Validate<GameCore::AI::Research>(const GameCore::AI::Research & controller) const {
    throw "TODO: reconstruct 0x200e9f0";
}
// XP2 pending 0x200e720
bool c6::ai_cities::Contract::Validate(const GameCore::AI::CityBuild & controller) const {
    throw "TODO: reconstruct 0x200e720";
}
// XP2 pending 0x200e620
bool c6::ai_cities::Contract::Validate(const GameCore::AI::CultureAi & controller) const {
    throw "TODO: reconstruct 0x200e620";
}
// XP2 pending 0x200e630
bool c6::ai_cities::Contract::Validate(const GameCore::AI::Diplomatic & controller) const {
    throw "TODO: reconstruct 0x200e630";
}
// XP2 pending 0x200e730
bool c6::ai_cities::Contract::Validate(const GameCore::AI::Economic & controller) const {
    throw "TODO: reconstruct 0x200e730";
}
// XP2 pending 0x200e740
bool c6::ai_cities::Contract::Validate(const GameCore::AI::Religious & controller) const {
    throw "TODO: reconstruct 0x200e740";
}
// XP2 pending 0x200e640
bool c6::ai_cities::Contract::Validate(const GameCore::AI::Research & controller) const {
    throw "TODO: reconstruct 0x200e640";
}
// XP2 pending 0x200f4f0
void c6::ai_cities::Contract::LogContract<GameCore::AI::CityBuild>(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const {
    throw "TODO: reconstruct 0x200f4f0";
}
// XP2 pending 0x200ea00
void c6::ai_cities::Contract::LogContract<GameCore::AI::Research>(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const {
    throw "TODO: reconstruct 0x200ea00";
}
// XP2 pending 0x20a8da0
void c6::ai_cities::Contract::LogContract<GameCore::AI::Economic>(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Economic & controller) const {
    throw "TODO: reconstruct 0x20a8da0";
}
// XP2 pending 0x217a5c0
void c6::ai_cities::Contract::LogContract<GameCore::AI::Religious>(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Religious & controller) const {
    throw "TODO: reconstruct 0x217a5c0";
}
// XP2 pending 0x200e750
void c6::ai_cities::Contract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const {
    throw "TODO: reconstruct 0x200e750";
}
// XP2 pending 0x200e650
void c6::ai_cities::Contract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const {
    throw "TODO: reconstruct 0x200e650";
}
// XP2 pending 0x200dca0
GameCore::IDType c6::ai_cities::Contract::GetId() const {
    throw "TODO: reconstruct 0x200dca0";
}
// XP2 pending 0x200dc60
GameCore::IDType c6::ai_cities::Contract::GetOwner() const {
    throw "TODO: reconstruct 0x200dc60";
}
// XP2 pending 0x1fe48c0
c6::ai_cities::Contract::ContractProgress c6::ai_cities::Contract::GetProgress() const {
    throw "TODO: reconstruct 0x1fe48c0";
}
// XP2 pending 0x1fe5790
int c6::ai_cities::Contract::GetPriority() const {
    throw "TODO: reconstruct 0x1fe5790";
}
// XP2 pending 0x1fe48e0
GameCore::FixedPoint c6::ai_cities::Contract::GetPresentValue() const {
    throw "TODO: reconstruct 0x1fe48e0";
}
// XP2 pending 0x200dcf0
int c6::ai_cities::Contract::GetTimeLimit() const {
    throw "TODO: reconstruct 0x200dcf0";
}
// XP2 pending 0x2702bf0
void c6::ai_cities::Contract::SetTimeLimit(int limit) {
    throw "TODO: reconstruct 0x2702bf0";
}
// XP2 pending 0x2019140
void c6::ai_cities::Contract::Claim(GameCore::IDType owner) {
    throw "TODO: reconstruct 0x2019140";
}
// XP2 pending 0x2021200
void c6::ai_cities::Contract::SubmitContract() {
    throw "TODO: reconstruct 0x2021200";
}
// XP2 pending 0x200df40
void c6::ai_cities::Contract::CompleteContract() {
    throw "TODO: reconstruct 0x200df40";
}
// XP2 pending 0x2021310
void c6::ai_cities::Contract::MarkContractAccepted() {
    throw "TODO: reconstruct 0x2021310";
}
// XP2 pending 0x26db260
int c6::ai_cities::Contract::TimeEstimate() const {
    throw "TODO: reconstruct 0x26db260";
}
// XP2 pending 0x201cd30
FAutoArchive & c6::ai_cities::Contract::GetAutoArchive() {
    throw "TODO: reconstruct 0x201cd30";
}
// XP2 pending 0x20185c0
c6::ai_cities::Contract::Contract() {
    throw "TODO: reconstruct 0x20185c0";
}
// XP2 pending 0x2018ae0
GameCore::AI::Control::Handle c6::ai_cities::Contract::InitializeBase(GameCore::PlayerTypes player, GameCore::IDType systemOwner, int priority) {
    throw "TODO: reconstruct 0x2018ae0";
}
// XP2 pending 0x200dc40
void c6::ai_cities::Contract::SetStatus(c6::ai_cities::Contract::ContractProgress status) {
    throw "TODO: reconstruct 0x200dc40";
}
// XP2 pending 0x200dc00
void c6::ai_cities::Contract::SetPresentValue(GameCore::FixedPoint value) {
    throw "TODO: reconstruct 0x200dc00";
}
// XP2 pending 0x200dcc0
void c6::ai_cities::Contract::SetEstimate(int estimate) {
    throw "TODO: reconstruct 0x200dcc0";
}
// XP2 pending 0x200d8d0
GameCore::PlayerTypes c6::ai_cities::Contract::GetPlayer() const {
    throw "TODO: reconstruct 0x200d8d0";
}
// XP2 pending 0x2018bd0
const char * c6::ai_cities::Contract::GetStatusString(c6::ai_cities::Contract::ContractProgress progress) const {
    throw "TODO: reconstruct 0x2018bd0";
}
// XP2 pending 0x2018be0
void c6::ai_cities::Contract::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2018be0";
}
// XP2 pending 0x2018cc0
void c6::ai_cities::Contract::Write(Serialization::OStream & stream) const {
    throw "TODO: reconstruct 0x2018cc0";
}
// XP2 pending 0x2018b80
void c6::ai_cities::Contract::InitArchive() {
    throw "TODO: reconstruct 0x2018b80";
}
// XP2 pending 0x2018e00
void c6::ai_cities::Contract::AddHandle() {
    throw "TODO: reconstruct 0x2018e00";
}
// XP2 pending 0x2018e20
bool c6::ai_cities::Contract::RemoveHandle() {
    throw "TODO: reconstruct 0x2018e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Economic
// XP2 pending 0x20a34b0
c6::ai_cities::EconomicAI::EconomicAI() {
    throw "TODO: reconstruct 0x20a34b0";
}
// XP2 pending 0x20a3b80
c6::ai_cities::EconomicAI::~EconomicAI() {
    throw "TODO: reconstruct 0x20a3b80";
}
// XP2 pending 0x20a3c80
bool c6::ai_cities::EconomicAI::Initialize(GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x20a3c80";
}
// XP2 pending 0x20a4280
void c6::ai_cities::EconomicAI::InitializePostLoad() {
    throw "TODO: reconstruct 0x20a4280";
}
// XP2 pending 0x20a42d0
void c6::ai_cities::EconomicAI::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    throw "TODO: reconstruct 0x20a42d0";
}
// XP2 pending 0x20a4380
bool c6::ai_cities::EconomicAI::IsInitialized() const {
    throw "TODO: reconstruct 0x20a4380";
}
// XP2 pending 0x20a4390
void c6::ai_cities::EconomicAI::Uninitialize() {
    throw "TODO: reconstruct 0x20a4390";
}
// XP2 pending 0x20a44b0
void c6::ai_cities::EconomicAI::AnalyzeIncome() {
    throw "TODO: reconstruct 0x20a44b0";
}
// XP2 pending 0x2127f70
GameCore::FixedPoint c6::ai_cities::EconomicAI::YieldBonus(GameCore::YieldTypes yield) const {
    throw "TODO: reconstruct 0x2127f70";
}
// XP2 pending 0x20a5a90
void c6::ai_cities::EconomicAI::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    throw "TODO: reconstruct 0x20a5a90";
}
// XP2 pending 0x20a47a0
bool c6::ai_cities::EconomicAI::TryPurchasePlot(const GameCore::PlotCoord & location) {
    throw "TODO: reconstruct 0x20a47a0";
}
// XP2 pending 0x20a5050
bool c6::ai_cities::EconomicAI::TryPurchaseBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building) {
    throw "TODO: reconstruct 0x20a5050";
}
// XP2 pending 0x20a5450
bool c6::ai_cities::EconomicAI::TryUpgradeUnit(GameCore::Unit::Instance * unit) {
    throw "TODO: reconstruct 0x20a5450";
}
// XP2 pending 0x20a5770
bool c6::ai_cities::EconomicAI::CanPurchasePlot(const GameCore::PlotCoord & location) const {
    throw "TODO: reconstruct 0x20a5770";
}
// XP2 pending 0x20a5850
bool c6::ai_cities::EconomicAI::CanAfford(GameCore::FixedPoint cost, c6::ai_cities::EconomicAI::SAVINGS_TYPE savings, GameCore::FixedPoint maxSlushFundPercentage) const {
    throw "TODO: reconstruct 0x20a5850";
}
// XP2 pending 0x20a5920
void c6::ai_cities::EconomicAI::Spend(GameCore::FixedPoint cost, c6::ai_cities::EconomicAI::SAVINGS_TYPE savings) {
    throw "TODO: reconstruct 0x20a5920";
}
// XP2 pending 0x20a5a60
GameCore::PlayerTypes c6::ai_cities::EconomicAI::GetOwner() const {
    throw "TODO: reconstruct 0x20a5a60";
}
// XP2 pending 0x20a5a70
void c6::ai_cities::EconomicAI::UnlockNewTradeRoute(GameCore::RouteTypes route) {
    throw "TODO: reconstruct 0x20a5a70";
}
// XP2 pending 0x20a3f70
void c6::ai_cities::EconomicAI::InitArchive() {
    throw "TODO: reconstruct 0x20a3f70";
}
// XP2 pending 0x20a3fe0
void c6::ai_cities::EconomicAI::InitializeSignals() {
    throw "TODO: reconstruct 0x20a3fe0";
}
// XP2 pending 0x20a7440
GameCore::AI::OffTurnProcessingStatus c6::ai_cities::EconomicAI::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    throw "TODO: reconstruct 0x20a7440";
}
// XP2 pending 0x20a7470
bool c6::ai_cities::EconomicAI::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    throw "TODO: reconstruct 0x20a7470";
}
// XP2 pending 0x20a7050
void c6::ai_cities::EconomicAI::DestroyUnitsForMaintenance(GameCore::FixedPoint maintenanceNeeded) {
    throw "TODO: reconstruct 0x20a7050";
}
// XP2 pending 0x20a3260
void c6::ai_cities::EconomicAI::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x20a3260";
}
// XP2 pending 0x20a3110
void c6::ai_cities::EconomicAI::Write(Serialization::OStream & stream) const {
    throw "TODO: reconstruct 0x20a3110";
}
// XP2 pending 0x20a6470
void c6::ai_cities::EconomicAI::PurchaseGreatPeople() {
    throw "TODO: reconstruct 0x20a6470";
}
// XP2 pending 0x20a69f0
void c6::ai_cities::EconomicAI::PurchasePlots() {
    throw "TODO: reconstruct 0x20a69f0";
}
// XP2 pending 0x20a6d80
void c6::ai_cities::EconomicAI::PayOffTribes() {
    throw "TODO: reconstruct 0x20a6d80";
}
#endif // XP2 scaffold
