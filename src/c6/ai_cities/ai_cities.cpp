#include "c6/ai_cities/ai_cities.hpp"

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
