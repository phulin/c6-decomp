#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/Buildings.hpp"
#include "PlotRows.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/City/Growth.hpp"

#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityConstruction.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Resources/Luxury.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "ConstructionFixture.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

constexpr std::int32_t food_unit = 256;
constexpr Simulation::Economic standard{100};
constexpr Simulation::Economic online{50};
constexpr Simulation::Economic quick{67};
constexpr Simulation::Economic epic{150};
constexpr Simulation::Economic marathon{300};

void Check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

template <typename Exception, typename Action>
void CheckThrows(Action action, const char* message) {
    try {
        action();
    } catch (const Exception&) {
        return;
    }
    throw std::runtime_error(message);
}

namespace py = Simulation::PlotYield;

struct WorkerYieldRules {
    Simulation::Map::LiveCityMap map{16, 12, true, false};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields rules{map, defs};
    py::Player player;
    std::map<py::Index, py::Hash> terrain_by_plot{};

    WorkerYieldRules() {
        rules.players.slots[0] = {0, &player};
        defs.yields = {{py::food}, {py::production}, {py::gold}, {py::science},
                       {py::culture}, {py::faith}};
    }

    void Set(Simulation::PlotCoord location, py::Index yield, py::Index amount) {
        const auto* plot = map.GetPlot(location);
        if (!plot) throw std::invalid_argument("worker test plot is outside the map");
        auto found = terrain_by_plot.find(plot->index);
        if (found == terrain_by_plot.end()) {
            const auto type = static_cast<py::Hash>(0x10000u + terrain_by_plot.size());
            defs.terrains.emplace_back().hash = type;
            found = terrain_by_plot.emplace(plot->index, type).first;
            rules.plots.at(plot->index).terrain = static_cast<py::Index>(defs.terrains.size() - 1);
        }
        defs.terrain_changes.push_back({found->second, {defs.yields.at(yield).hash, amount}});
    }

    void Clear(Simulation::PlotCoord location) {
        const auto* plot = map.GetPlot(location);
        if (!plot) throw std::invalid_argument("worker test plot is outside the map");
        const auto type = static_cast<py::Hash>(0x20000u + terrain_by_plot.size());
        defs.terrains.emplace_back().hash = type;
        terrain_by_plot[plot->index] = type;
        rules.plots.at(plot->index).terrain = static_cast<py::Index>(defs.terrains.size() - 1);
    }
};

void CheckGrowthConstruction() {
    using namespace Simulation;
    GameCore::City::Growth g;
    Check(!g.parent && g.feature_appeal.empty() && !g.extra_appeal && !g.universal_fresh_water &&
          g.sources.housing == HousingModifiers{} && g.sources.amenities == AmenityModifiers{} &&
          !g.food_q8 && !g.other_growth_q8, "empty growth state before parent initialization");
    Check(g.last_starving == INT32_MIN && g.last_food_focus == INT32_MIN &&
          g.last_housing == INT32_MIN && g.last_low_amenities == INT32_MIN,
          "four independent clocks start at the signed minimum");
    CheckThrows<std::logic_error>([&] { (void)g.GetCity(); }, "uninitialized growth has no city");
    Test::ConstructionFixture f;
    f.gameplay.Initialize(12345);
    GameCore::City::Instance city{{0, 65537}, f.grants.State(0).religion,
                            FoundCity::CityConstruction{&f.cities}};
    Check(&city.GetGrowth().GetCity() == &city && &city.growth == &city.GetGrowth().sources &&
          city.growth.housing == HousingModifiers{} && city.growth.amenities == AmenityModifiers{} &&
          city.GetGrowth().GetFood() == 0 && !f.gameplay.calls && f.gameplay.seed == 12345,
          "live city binds its own freshly initialized growth without gameplay draws");
}

void CheckGrowthDestruction() {
    using namespace Simulation;
    Test::ConstructionFixture f;
    f.gameplay.Initialize(987);
    f.city.city.population = 4;
    f.city.EditGrowth().feature_appeal = {{2, 5}};
    GameCore::City::Growth g;
    g.Initialize(f.city);
    g.feature_appeal = {{1, 3}, {2, -7}};
    std::destroy_at(&g);
    std::construct_at(&g);
    Check(g.feature_appeal.empty() && !g.parent && f.city.city.population == 4 &&
          f.city.GetGrowth().GetFeatureAppealModifier(2) == 5 &&
          &f.city.GetGrowth().GetCity() == &f.city && f.gameplay.seed == 987 && !f.gameplay.calls,
          "destroying populated growth leaves the borrowed city and its modifiers intact");
}

void CheckGrowthAssignment() {
    using namespace Simulation;
    Test::ConstructionFixture f;
    f.gameplay.Initialize(377);
    GameCore::City::Instance target{{1, 17}, f.grants.State(1).religion};
    auto& from = f.city.EditGrowth();
    auto& to = target.EditGrowth();
    from.feature_appeal = {{1, -5}, {2, 7}};
    from.extra_appeal = -3;
    from.universal_fresh_water = true;
    from.food_q8 = -384;
    from.other_growth_q8 = 11;
    from.last_starving = 22;
    from.last_food_focus = -23;
    from.last_housing = 24;
    from.last_low_amenities = 25;
    const HousingModifiers housing{1, 2, -3, 4, 5, 6, 7, 8, 9};
    const AmenityModifiers amenities{1, 2, 3, -4, 5, 6, 7, 8, 9, 10, 11, 12, 13, -14, 15};
    static_cast<HousingModifiers&>(f.city.growth.housing) = housing;
    static_cast<AmenityModifiers&>(f.city.growth.amenities) = amenities;
    f.city.growth.amenities.queue = &f.city.queue;
    const int tiles[]{4, 1};
    target.growth.food.plot_food = tiles;
    target.growth.amenities.queue = &target.queue;
    target.growth.amenities.extra_per_local_luxury = 42;
    target.growth.housing.housing_per_district = 17;
    to.feature_appeal = {{0, 3}};
    Check(&(to = from) == &to && &to.GetCity() == &f.city &&
          to.feature_appeal.size() == 2 && to.feature_appeal[0].feature == 1 &&
          to.feature_appeal[0].amount == -5 && to.feature_appeal[1].amount == 7 &&
          to.extra_appeal == -3 && to.universal_fresh_water && to.food_q8 == -384 &&
          to.other_growth_q8 == 11 && to.last_starving == 22 && to.last_food_focus == -23 &&
          to.last_housing == 24 && to.last_low_amenities == 25, "assignment copies all growth values");
    Check(target.growth.housing == housing && target.growth.amenities == amenities &&
          target.growth.amenities.queue == &target.queue && target.growth.food.plot_food.data() == tiles &&
          target.growth.amenities.extra_per_local_luxury == 42 &&
          target.growth.housing.housing_per_district == 17,
          "growth assignment preserves the target's external queries and other components");
    from.feature_appeal.clear();
    const GameCore::City::Growth& alias = to;
    Check(&(to = alias) == &to && to.GetFeatureAppealModifier(1) == -5,
          "self assignment retains an independent appeal vector");
    GameCore::City::Growth copy(to);
    Check(copy.parent == &f.city && copy.feature_appeal.size() == 2 &&
          !copy.sources.amenities.queue && copy.sources.food.plot_food.empty(),
          "local value copies carry no transient queries");
    // Moving a value also uses copy assignment, so local views stay put.
    to = std::move(copy);
    Check(&to.GetCity() == &f.city && &target.growth == &to.sources &&
          target.growth.amenities.queue == &target.queue && to.GetFeatureAppealModifier(2) == 7,
          "rvalue assignment preserves query bindings");
    // FAutoVariable<Growth>::reset assigns a newly constructed value.
    to = GameCore::City::Growth{};
    Check(!to.parent && !to.food_q8 && !to.other_growth_q8 && to.feature_appeal.empty() &&
          !to.extra_appeal && !to.universal_fresh_water && to.last_housing == INT32_MIN &&
          target.growth.housing == HousingModifiers{} && target.growth.amenities == AmenityModifiers{} &&
          target.growth.amenities.queue == &target.queue && target.growth.food.plot_food.data() == tiles,
          "reset clears the parent and stored modifiers without replacing the source view");
    to.Initialize(target);
    Check(&to.GetCity() == &target && !f.gameplay.calls && f.gameplay.seed == 377,
          "assignment and reset consume no gameplay RNG");
}

void CheckGrowthEditCity() {
    using namespace Simulation;
    Test::ConstructionFixture f;
    f.gameplay.Initialize(1313);
    City detached{12, 3839};
    auto& g = detached.growth;
    CheckThrows<std::logic_error>([&] { (void)g.EditCity(); }, "edit needs a parent");
    g.Initialize(f.city);
    Check(&g.EditCity() == &f.city, "edit returns the live record");
    g.EditCity().city.population = 1;
    GameCore::City::Growth::AddGrowth(detached, 768, standard);
    Check(f.city.city.GetPopulation() == 2 && detached.GetPopulation() == 12 &&
          g.GetFood() == 767 && f.city.GetGrowth().GetFood() == 0,
          "threshold and population change use the bound city while growth keeps the carry");
    GameCore::City::Growth::AddGrowth(detached, -768, standard);
    Check(f.city.city.GetPopulation() == 1 && g.GetFood() == 3072,
          "starvation edits the parent before the reduced threshold refill");
    GameCore::City::Growth::AddGrowth(detached, -3073, standard);
    Check(f.city.city.GetPopulation() == 1 && g.GetFood() == 0 &&
          f.gameplay.seed == 1313 && !f.gameplay.calls, "one citizen survives without an RNG draw");
}

void CheckPopulationBroadcast() {
    using namespace Simulation;
    Test::ConstructionFixture f;
    f.gameplay.Initialize(311);
    f.map_rng.Initialize(534);
    auto& record = f.city;
    auto& city = record.city;
    record.districts.Initialize(record, f.cities);
    std::string sequence;
    auto off = f.game.GetSignals().city_population_changed.Subscribe(
        [&](const GameCore::City::Instance* source, int delta) {
            Check(source == &record && delta == 1, "population signal identity and delta");
            sequence += 'S';
        });
    GameCore::Player::ComponentID reported;
    int count = -1;
    record.population_report = [&](auto type, auto key, int population) {
        Check(type == 0x10419f1f, "population event hash");
        reported = key;
        count = population;
        sequence += 'R';
    };
    GameCore::City::Growth g;
    CheckThrows<std::logic_error>([&] { g.BroadcastPopulationChange(); },
                                  "unbound broadcast cannot dispatch");
    g.Initialize(record);
    city.population = 1;
    city.growth.food_q8 = 3839;
    g.BroadcastPopulationChange();
    Check(sequence == "R" && reported == record.GetComponentID() && count == 1 &&
          city.growth.GetFood() == 3839 && !record.citizens.unassigned,
          "broadcast reads the parent without changing workers, food or sending a signal");
    sequence.clear();
    city.ChangePopulation(-1);
    Check(sequence.empty() && city.population == 1, "no signal or report for rejected change");
    PopulationEffects effects{record.citizens};
    effects.workers.city = {3, 0x55550001};
    effects.faith = &record.faith;
    effects.religions = &f.religions;
    effects.workers.food_surplus_q8 = [&] { sequence += 'W'; return 0; };
    effects.signal = [&](const City&, int) {
        sequence += 's';
        Check(city.population == 2 && city.growth.GetFood() == 767, "signal sees post-growth value");
        city.population = 3;
    };
    effects.report_population = [&](WorkerCityID key, int population) {
        Check(key == record.key && population == 3, "scoped report reads the live ID and population");
        sequence += 'r';
    };
    GameCore::City::Growth::AddGrowth(city, 768, standard, &effects);
    Check(sequence == "WSsRr" && count == 3 && reported == record.GetComponentID(),
          "workers and religion precede both signals and the shared report payload");
    sequence.clear();
    city.ChangePopulation(1);
    Check(sequence == "SR" && count == 4, "live city reports with no scoped observers");
    off();
    sequence.clear();
    GameCore::City::Instance other{{2, 0x88880042}, f.grants.State(2).religion};
    other.city.population = 9;
    other.population_report = record.population_report;
    g.Initialize(other);
    g.BroadcastPopulationChange();
    Check(sequence == "R" && count == 9 && reported == GameCore::Player::ComponentID{GameCore::PlayerTypes(2), 0x88880042, GameCore::Player::ComponentID::CITY},
          "rebinding selects the new owner's full component ID and population");
    other.population_report = {};
    g.BroadcastPopulationChange();
    Check(sequence == "R" && !f.gameplay.calls && f.gameplay.seed == 311 &&
          !f.map_rng.calls && f.map_rng.seed == 534, "no draws with or without a listener");
}

void CheckThresholds() {
    constexpr std::array<std::int32_t, 10> standard_thresholds{
        15, 24, 33, 44, 55, 66, 77, 89, 101, 114,
    };
    std::int32_t population = 1;
    for (const auto threshold : standard_thresholds) {
        Check(standard.GetGrowthThreshold(population) == threshold, "Standard threshold");
        ++population;
    }

    Check(standard.GetGrowthThreshold(1601) == 76815, "large population, exact nonlinear term");
    Check(standard.GetGrowthThreshold(65537) == 524303, "Q8 nonlinear term wraps before scaling");
    Check(standard.GetGrowthThreshold(INT32_MAX) == -1, "out-of-range float converts to zero Q8");
    Check(online.GetGrowthThreshold(3) == 16, "Online threshold");
    Check(quick.GetGrowthThreshold(3) == 22, "Quick threshold");
    Check(epic.GetGrowthThreshold(3) == 50, "Epic threshold");
    Check(marathon.GetGrowthThreshold(3) == 101, "Marathon retains fractional food during scaling");
    Check(standard.GetGrowthThreshold(0) == 7 && standard.GetGrowthThreshold(-1) == -1 &&
          standard.GetGrowthThreshold(INT32_MIN) == 7,
          "nonpositive inputs retain the wrapped linear term and a zero nonlinear term");
}

void CheckGameSpeedAdjustment() {
    using Limits = std::numeric_limits<std::int32_t>;
    Check(online.AdjustForGameSpeed(-3) == -1, "speed truncates toward zero");
    Check(quick.AdjustForGameSpeed(300) == 201, "Quick scales Q8 food by 67 percent");
    Check(marathon.AdjustForGameSpeed(Limits::max()) == Limits::max(),
        "speed saturates at the signed maximum");
    Check(marathon.AdjustForGameSpeed(Limits::min()) == Limits::min(),
        "speed saturates at the signed minimum");
    CheckThrows<std::invalid_argument>([] { (void)Simulation::Economic{75}.AdjustForGameSpeed(1); },
        "unsupported game speed");
}

void CheckFoodConsumption() {
    Check(standard.GetFoodConsumption(7) == 14, "food consumption is two per citizen");
    Check(standard.GetFoodConsumption(1001) == 2002 && standard.GetFoodConsumption(0) == 0 &&
          standard.GetFoodConsumption(-1) == -2 && standard.GetFoodConsumption(INT32_MAX) == -2,
          "stock consumption retains signed low word");
}

void CheckFood() {
    const Simulation::City city{7, 1023};
    Check(city.growth.GetFood() == 1023, "food preserves raw Q8");
}

void CheckFoodSurplus() {
    const Simulation::City city{7, 1023};
    Check(GameCore::City::Growth::GetFoodSurplus(city, 13 * food_unit + 1, standard) == -food_unit + 1,
        "negative food surplus preserves fractions");
    Check(GameCore::City::Growth::GetFoodSurplus(city, 14 * food_unit + 1, standard) == 1,
        "positive food surplus preserves fractions");
    constexpr auto minimum_yield = std::numeric_limits<std::int32_t>::min();
    Check(GameCore::City::Growth::GetFoodSurplus(city, minimum_yield, standard) == INT32_MAX - 3583,
          "food subtraction wraps below the signed minimum");
    Check(GameCore::City::Growth::GetFoodSurplus({1 << 23, 0}, 7, standard) == 7 &&
          GameCore::City::Growth::GetFoodSurplus({INT32_MAX, 0}, 1, standard) == 513,
          "consumption shifts to Q8 before subtraction");
}

void CheckPlotWorkers() {
    GameCore::City::Citizens citizens{{{}, {0, 1}, {1, -1}}, 2, 0};
    Check(citizens.GetPlotIndexWorkers(-1) == 0 && citizens.GetPlotIndexWorkers(3) == 0,
        "outside the city plot array");
    citizens.AssignCitizenToWorkPlot(-1, 1);
    citizens.AssignCitizenToWorkPlot(3, 1);
    citizens.AssignCitizenToWorkPlot(0, 0, false);
    Check(citizens.GetPlotIndexWorkers(0) == 1 && citizens.assigned == 0 &&
            citizens.unassigned == 2, "center does not consume a citizen");
    citizens.AssignCitizenToWorkPlot(1, 1);
    citizens.AssignCitizenToWorkPlot(1, 1);
    Check(citizens.GetPlotIndexWorkers(1) == 2 && citizens.assigned == 1 &&
            citizens.unassigned == 1, "capacity applies only to ordinary workers");
    const std::int32_t yields[] = {2, 3, 5, 9};
    Check(Simulation::City::GetFoodFromTiles({yields}, citizens) == 8 * food_unit,
        "positive combined count multiplies whole plot yield");
    citizens.AssignCitizenToWorkPlot(1, 0, false);
    Check(citizens.GetPlotIndexWorkers(1) == 3 && citizens.assigned == 2 &&
            citizens.unassigned == 1, "unchecked placement bypasses capacity and pool");
}

void CheckWorkerScores() {
    using Simulation::SimpleScoring;
    const Simulation::WorkerYield yields[] = {{2, true}, {0, true, true}, {1}, {3, true}};
    WorkerYieldRules world;
    Simulation::WorkerPlot plots[6]{};
    plots[5].location = world.map.GetPlotXY(5);
    world.Set(plots[5].location, 0, 4);
    world.Set(plots[5].location, 1, 3);
    world.Set(plots[5].location, 2, 7);
    world.Set(plots[5].location, 3, -1);
    Simulation::WorkerInputs inputs{.plots = plots, .yields = yields};
    inputs.yield_rules = &world.rules;
    SimpleScoring score;
    Check(score.plot == -1 && score.food == 0 && score.favored == 0 && score.other == 0,
        "empty score has no plot and zero totals");
    const auto candidate = [](int plot, int food, int favored, int other) {
        SimpleScoring result;
        result.plot = plot;
        result.food = food;
        result.favored = favored;
        result.other = other;
        return result;
    };
    score.Initialize(5, inputs);
    Check(score.plot == 5 && score.food == 4
        && score.favored == 5 && score.other == 6,
        "live yields in definition order, disfavored food and single-weight gold");
    score.Initialize(5, inputs);
    Check(score.food == 8 && score.favored == 10 && score.other == 12,
        "Initialize accumulates into the existing score");
    const auto total = score + candidate(6, 2, 3, -1);
    Check(total.plot == -1 && total.food == 10 && total.favored == 13 && total.other == 11,
        "score sums discard the plot");
    const auto wrapped = candidate(-1, 0, 0, std::numeric_limits<int>::max())
        + candidate(-1, 0, 0, 1);
    Check(wrapped.other == std::numeric_limits<int>::min(), "signed score addition wraps");
    Check(total > score && !(score > score) && !(score > total)
        && candidate(-1, 0, 10, 13) > score,
        "strict favored then other comparison ignores food");
    const auto enough = candidate(1, 2, 0, 1);
    const auto better = candidate(2, 1, 0, 5);
    Check(enough.Beats(better, 2) && better.Beats(enough, 2)
        && !enough.Beats(better, 3) && !enough.Beats(better, 1),
        "crossing the food deficit overrides a lower score only in one direction");

    SimpleScoring choices[] = {better, enough};
    Check(!Simulation::SelectWorkerCandidates({}, 1, 2) && !Simulation::SelectWorkerCandidates(choices, 0, 2)
        && choices[0].plot == 2, "empty range and zero workers");
    Check(Simulation::SelectWorkerCandidates(choices, 1, 2) == 1 && choices[0].plot == 1,
        "worker assignment forwards the food deficit to the solver");
    SimpleScoring candidates[] = {candidate(1, 0, 0, 5), candidate(2, 0, 0, 5),
        candidate(3, 0, 1, 0), candidate(4, 0, 0, 0)};
    Check(Simulation::SelectWorkers(candidates, 0, 0) == 0 && candidates[0].plot == 1,
        "no available citizens leaves candidates untouched");
    Check(Simulation::SelectWorkers(candidates, 2, 0) == 2 && candidates[0].plot == 3
        && candidates[1].plot == 1 && candidates[2].plot == 3 && candidates[3].plot == 4,
        "knapsack keeps first tie and overwrites only the prefix in reverse row order");
    SimpleScoring deficit[] = {better, enough};
    Check(Simulation::SelectWorkers(deficit, 1, 2) == 1 && deficit[0].plot == 1,
        "food target changes the selected prefix");
    SimpleScoring sparse[] = {candidate(1, 0, 0, 0), candidate(2, 1, 0, 1)};
    Check(Simulation::SelectWorkers(sparse, 4, 0) == 1 && sparse[0].plot == 2,
        "unfilled slots and zero scores are allowed");
}

void CheckWorkerCapacity() {
    Simulation::WorkerPlot plots[] = {{}, {.location = {1, 0}}};
    const Simulation::WorkerYield yields[] = {{2}, {0}, {1}};
    Simulation::WorkerInputs inputs{.city = {7, 19}, .plots = plots, .yields = yields};
    WorkerYieldRules world;
    py::Player player;
    world.rules.players.slots[7] = {7, &player};
    world.Set(plots[1].location, 0, -1);
    world.Set(plots[1].location, 1, 1);
    inputs.yield_rules = &world.rules;
    auto capacity = [&] { return GameCore::City::Citizens::GetPlotWorkerCapacity(1, inputs); };
    auto& plot = plots[1];
    Check(!GameCore::City::Citizens::CanWork(-1, inputs) && !GameCore::City::Citizens::CanWork(0, inputs)
        && GameCore::City::Citizens::GetPlotWorkerCapacity(2, inputs) == 0, "missing plot and city center");
    plot.present = false;
    Check(!GameCore::City::Citizens::CanWork(1, inputs) && capacity() == 0, "null plot");
    plot.present = true;
    plot.working_city_matches = false;
    Check(capacity() == 0, "different working city");
    plot.working_city_matches = true;
    plot.wonder = true;
    Check(capacity() == 0, "wonder plot");
    plot.wonder = false;
    plot.impassable = true;
    plot.owner_can_work_impassable = true;
    Check(capacity() == 0, "impassable requires a plot owner");
    plot.owner = 2;
    plot.owner_can_work_impassable = false;
    Check(capacity() == 0, "impassable terrain denied");
    plot.owner_can_work_impassable = true;
    plot.fallout = true;
    Check(capacity() == 0, "fallout denied before yield eligibility");
    plot.allowed_to_work_fallout = true;
    Check(capacity() == 1, "capacity requires a positive live yield");
    plot.improvement_workable = false;
    Check(capacity() == 0, "unworkable improvement");
    plot.improvement_workable = true;
    plot.district = true;
    Check(capacity() == 0, "incomplete district");
    plot.district_complete = true;
    plot.district_pillaged = true;
    plot.district_slots = 1;
    Check(capacity() == 0, "pillaged district");
    plot.district_pillaged = false;
    const Simulation::WorkerBuilding buildings[] = {{2}, {4, true}, {}, {-1}};
    plot.buildings = buildings;
    Check(capacity() == 2, "district plus signed intact building slots");
    plot.district_slots.reset();
    Check(capacity() == 1, "missing district slots still allow building slots");
    plot.district_slots = -2;
    Check(capacity() == -1 && GameCore::City::Citizens::CanWork(1, inputs), "CanWork checks nonzero capacity");
    world.Clear(plot.location);
    Check(capacity() == 0, "no positive yield excludes even a district");
}

void CheckWorkerReports() {
    Simulation::WorkerPlot plots[] = {{}, {.location = {3, 7}, .improvement = 4, .improvement_owner = 1}};
    Simulation::WorkerInputs inputs{.city = {1, 13}, .plots = plots};
    GameCore::City::Citizens citizens{{{}, {}}, 2};
    std::vector<int> events;
    inputs.report_workers = [&](Simulation::WorkerCityID id, Simulation::PlotCoord where, int count, int extra) {
        Check(id == inputs.city && where == plots[1].location && extra == 0,
            "worker event city, plot and extra payload");
        events.push_back(count);
    };
    inputs.report_improvement = [&](Simulation::PlotCoord where, Simulation::ImprovementWork kind) {
        Check(where == plots[1].location, "improvement location");
        events.push_back(kind == Simulation::ImprovementWork::Started ? 11 : 12);
    };
    citizens.SendPlotIndexWorkerChange(1, 0, inputs);
    plots[1].present = false;
    citizens.SendPlotIndexWorkerChange(1, 1, inputs);
    plots[1].present = true;
    citizens.AssignCitizenToWorkPlot(1, 2, true, &inputs);
    citizens.AssignCitizenToWorkPlot(1, 2, true, &inputs);
    citizens.AssignCitizenToWorkPlot(1, 2, true, &inputs);
    citizens.plots[1].ordinary = 0;
    citizens.SendPlotIndexWorkerChange(1, 2, inputs);
    plots[1].improvement_owner = 2;
    citizens.SendPlotIndexWorkerChange(1, 1, inputs);
    Check(events == std::vector<int>({1, 11, 2, 0, 12, 0}),
        "only changed valid plots report, owned improvement boundaries follow worker event");
}

void CheckWorkerAssignment() {
    Simulation::WorkerPlot plots[] = {{}, {.location = {1, 0}}, {.location = {2, 0}}, {.present = false}};
    const Simulation::WorkerYield yields[] = {{1}, {0}};
    Simulation::WorkerInputs inputs{.city = {3, 4}, .plots = plots, .yields = yields};
    WorkerYieldRules world;
    py::Player player;
    world.rules.players.slots[3] = {3, &player};
    world.Set(plots[1].location, 1, 4);
    world.Set(plots[2].location, 0, 1);
    inputs.yield_rules = &world.rules;
    GameCore::City::Citizens citizens{{{1}, {}, {}, {}}, 1};
    const Simulation::OtherOwningCity other{inputs.city};
    auto copy = other;
    Simulation::OtherOwningCity moved(std::move(copy));
    Check(!moved({3, 4}) && moved({2, 4}) && !copy({3, 4}), "moved filter retains typed city ID");
    Check(!other({3, 4}) && other({3, 5}) && other({2, 4}), "appeal predicate compares both fields");

    std::vector<int> calls;
    inputs.food_surplus_q8 = [&] { calls.push_back(90); return -1; };
    inputs.report_workers = [&](auto, Simulation::PlotCoord where, int count, int) {
        calls.push_back(30 + where.x * 2 + count);
    };
    Check(citizens.TryAssignAllWorkers(true, inputs) && citizens.plots[2].ordinary == 1
        && citizens.assigned == 1 && citizens.unassigned == 0,
        "negative fractional surplus rounds down and selects a one-food plot");
    Check(calls == std::vector<int>({90, 35}), "live yield queries and worker reporting");
    calls.clear();
    citizens.ChangeNumCitizens({1, 0}, 0, inputs);
    Check(!calls.empty() && calls.front() == 90 && citizens.assigned == 1,
        "zero pool still scores every candidate");
    citizens.ChangeNumCitizens({2, 0}, 1, inputs);
    Check(citizens.plots[1].ordinary == 1 && citizens.assigned == 2 && calls.back() == 33,
        "positive pool assigns incrementally with immediate report");
    calls.clear();
    citizens.ChangeNumCitizens({1, 0}, -1, inputs);
    Check(citizens.plots[1].ordinary == 0 && citizens.plots[2].ordinary == 1
        && citizens.assigned == 1 && calls.back() == 32, "negative pool triggers reallocation");

    citizens = {{{1}, {0, 1}, {}, {}}, 3};
    inputs.normal_capacity = 2;
    calls.clear();
    Check(citizens.TryAssignAllWorkers(false, inputs) && citizens.plots[1].ordinary == 0
    && citizens.plots[2].ordinary == 2 && citizens.unassigned == 1 && calls.back() == 90,
        "forced count is subtracted twice, duplicate slots assigned with reports disabled");
    Check(citizens.GetPlotForcedWorkers(-1) == 0 && citizens.GetPlotForcedWorkers(4) == 0
        && citizens.GetPlotForcedWorkers(1) == 1, "forced count is bounded by city indices");

    citizens = {{{1}, {}, {}, {}}, 1};
    plots[2].present = false;
    world.Clear(plots[1].location);
    Check(citizens.TryAssignAllWorkers(true, inputs)
        && citizens.assigned == 0 && citizens.unassigned == 1,
        "assignment skips a plot with no live yield");
    plots[1].present = false;
    Check(citizens.TryAssignAllWorkers(true, inputs) && citizens.unassigned == 1,
        "empty candidate list still returns true");
}

void CheckWorkerReset() {
    const Simulation::City city{2, 0};
    Simulation::WorkerPlot plots[] = {{}, {.location = {1, 0}}, {.location = {2, 0}}, {.location = {3, 0}}};
    const Simulation::WorkerYield yields[] = {{0}};
    Simulation::WorkerInputs inputs{.plots = plots, .yields = yields};
    WorkerYieldRules world;
    for (int plot = 1; plot < 4; ++plot) world.Set(plots[plot].location, 0, plot);
    inputs.yield_rules = &world.rules;
    inputs.food_surplus_q8 = [] { return 0; };
    std::vector<int> reports;
    inputs.report_workers = [&](auto, Simulation::PlotCoord where, int count, int) {
        reports.push_back(where.x * 10 + count);
    };
    GameCore::City::Citizens citizens{{{}, {1, 3}, {1, 1}, {}}, -2, 2};
    citizens.RemoveAllCitizenWorkers(city, true, inputs);
    Check(citizens.assigned == 0 && citizens.unassigned == 0 && citizens.plots[1].forced == 1
        && reports == std::vector<int>({12, 1, 11, 21}),
        "cap forced slots first, restore center and clear ordinary workers in index order");
    citizens.plots[3].forced = 1;
    citizens.RemoveAllCitizenWorkers({1, 0}, false, inputs);
    Check(citizens.plots[1].forced == 0 && citizens.plots[2].forced == 1
        && citizens.plots[3].forced == 1 && citizens.unassigned == 0 && reports.size() == 4,
        "XP2 exits after the first partial release and zeroes the remaining deficit");
    citizens = {{{1}, {}, {0, 1}, {1}}, 0, 1};
    reports.clear();
    inputs.food_surplus_q8 = [&] {
        Check(citizens.assigned == 0 && citizens.unassigned == 1 && citizens.plots[3].ordinary == 0,
            "food query sees reset workers and population less forced count");
        return 0;
    };
    citizens.ReallocateCitizens(city, inputs);
    Check(citizens.plots[3].ordinary == 1 && reports == std::vector<int>({21}),
        "deferred reporting compares prior ordinary against new combined count");
    inputs.food_surplus_q8 = [] { return 0; };
    citizens = {{{}, {}, {}, {}}};
    reports.clear();
    plots[0].present = false;
    citizens.DoFoundCity(city, inputs);
    Check(reports.empty() && citizens.plots[0].ordinary == 0, "founding without a center stops");
    plots[0].present = true;
    citizens.DoFoundCity(city, inputs);
    Check(reports == std::vector<int>({1, 21, 31}) && citizens.assigned == 2,
        "founding reports center first then reallocates in increasing report order");
    citizens.AssignCitizens({1, 0}, inputs);
    Check(reports.back() == 20 && citizens.assigned == 1 && citizens.plots[3].ordinary == 1,
        "turn assignment invokes reallocation");
}

void CheckPopulationEffects() {
    Simulation::City city{1, 3839};
    GameCore::City::Citizens citizens{{{1}, {1}, {}}, 0, 1};
    const Simulation::WorkerPlot plots[] = {{}, {.location = {1, 0}}, {.location = {2, 0}}};
    const Simulation::WorkerYield yields[] = {{0}};
    const int food[] = {2, 2, 2};
    WorkerYieldRules world;
    world.Set(plots[1].location, 0, 2);
    world.Set(plots[2].location, 0, 2);
    Simulation::GrowthSources sources;
    sources.food.plot_food = food;
    sources.food.other_base_q8 = food_unit;  // Granary
    Simulation::PopulationEffects effects{citizens, {.city = {0, 65536}, .plots = plots, .yields = yields}};
    auto& workers = effects.workers;
    std::vector<int> calls;
    workers.food_surplus_q8 = [&] {
        calls.push_back(1);
        return GameCore::City::Growth::GetFoodSurplus(city, city.GetFoodYield(sources, citizens), standard);
    };
    workers.yield_rules = &world.rules;
    workers.report_workers = [&](auto, auto, int, int) { calls.push_back(2); };
    int expected_delta = 1;
    int expected_population = 2;
    effects.signal = [&](const Simulation::City& changed, int delta) {
        Check(&changed == &city && delta == expected_delta, "population signal carries delta");
        calls.push_back(4);
    };
    effects.report_population = [&](Simulation::WorkerCityID id, int count) {
        Check(id == workers.city && count == expected_population, "report carries absolute population");
        calls.push_back(5);
    };
    city.ChangePopulation(-1, &effects);
    city.ChangePopulation(-5, &effects);
    Check(city.GetPopulation() == 1 && calls.empty(), "reject nonpositive result before all effects");

    GameCore::City::Growth::DoCityGrowth(city, {city.GetFoodYield(sources, citizens), 8, 2}, standard, &effects);
    Check(calls == std::vector<int>({1, 2, 4, 5}) && city.growth.GetFood() == 767
        && city.GetFoodYield(sources, citizens) == 1792 && citizens.plots[2].ordinary == 1,
        "Granary growth reaches automatic assignment, signal and report");
    calls.clear();
    GameCore::City::Growth::DoCityGrowth(city, {city.GetFoodYield(sources, citizens), 8, 2}, standard, &effects);
    Check(city.growth.GetFood() == 1535 && calls.empty(), "no population callbacks below threshold");

    expected_delta = -1;
    expected_population = 1;
    GameCore::City::Growth::AddGrowth(city, -1536, standard, &effects);
    Check(calls == std::vector<int>({1, 2, 4, 5}) && city.growth.GetFood() == 2304,
        "starvation callback sees negative food before refill from full deficit");
    calls.clear();
    GameCore::City::Growth::AddGrowth(city, -2305, standard, &effects);
    Check(calls.empty() && city.growth.GetFood() == 0, "population one starvation suppresses effects");

    expected_delta = 0;
    city.ChangePopulation(0, &effects);
    Check(calls == std::vector<int>({1, 4, 5}), "zero delta still reports and signals");
    expected_delta = 1;
    expected_population = 2;
    GameCore::City::Growth::AddGrowth(city, 39 * food_unit + 1, standard, &effects);
    Check(city.growth.GetFood() == 23 * food_unit, "carryover cap follows the callbacks");

    calls.clear();
    effects.signal = [&](const Simulation::City&, int) { city.population = 3; };
    effects.report_population = [&](auto, int count) {
        Check(count == 3, "event reads population after signal");
        calls.push_back(5);
    };
    city.ChangePopulation(0, &effects);
    Check(calls == std::vector<int>({1, 5}), "report reflects a subscriber write");
    city = {1, 1};
    calls.clear();
    CheckThrows<std::invalid_argument>([&] {
        GameCore::City::Growth::AddGrowth(city, 15 * food_unit, Simulation::Economic{75}, &effects);
    }, "speed validation precedes effects");
    Check(calls.empty() && city.GetPopulation() == 1 && city.growth.GetFood() == 1,
        "rejected growth leaves subscribers untouched");

    city = {1, 0};
    citizens = {{{1}, {1}, {}}, 0, 1};
    effects.signal = [&](const Simulation::City&, int delta) {
        calls.push_back(delta);
        throw std::runtime_error("subscriber failed");
    };
    CheckThrows<std::runtime_error>([&] { city.ChangePopulation(3, &effects); },
        "subscriber exception propagates");
    Check(calls == std::vector<int>({1, 2, 3}) && city.GetPopulation() == 4
        && citizens.assigned == 2 && citizens.unassigned == 2,
        "subscriber failure preserves earlier writes and skips reporting");
}

void CheckBuildingFood() {
    using Simulation::City;
    const std::int32_t changes[] = {2, -1};
    GameCore::Definition::Building_XP2 buildings[4]{};
    buildings[0].present = buildings[1].present = buildings[2].present = true;
    buildings[0].food = {.base = 1, .powered_changes = changes,
        .per_era = 2, .era_created = 1, .adjustment = 3, .feature = -1,
        .modifier_percent = 25, .city_states = -2};
    buildings[1].food.base = -1;
    buildings[2].pillaged = true;
    buildings[2].food.base = 7;
    buildings[3].food.base = 8;
    Simulation::GrowthSources sources{buildings};
    const auto& food = buildings[0].food;
    Check(City::CalculateFoodFromBuildingType(food, false, 1) == food_unit &&
            City::CalculateFoodFromBuildingType(food, true, 1) == 4 * food_unit,
        "powered bonus once per matching row");
    Check(City::ApplyBuildingFoodModifiers(food_unit, food) == 448,
        "local and feature before percentage, city states after");
    Check(City::ApplyBuildingFoodModifiers(-257, {.modifier_percent = 10}) == -282,
        "negative building percentage product divides toward zero");
    Check(City::CalculateFoodFromOwnedBuilding(buildings[0], sources) == 448,
        "negative age has no era adjustment");
    sources.amenities.fully_powered = true;
    sources.food.powered_row_bonus = 1;
    sources.food.current_era = 3;
    Check(City::CalculateFoodFromOwnedBuilding(buildings[0], sources) == 2688,
        "power and elapsed eras precede building modifiers");
    Check(City::CalculateFoodFromBuildings(sources) == 2432,
        "signed sum excludes absent and pillaged buildings");
    buildings[3].regional_range = 6;
    CheckThrows<std::invalid_argument>([&] { (void)City::CalculateFoodFromBuildings(sources); },
        "a regional type may affect a city without a local copy");
}

void CheckFoodYield() {
    const Simulation::City city{3, 513};
    const GameCore::City::Citizens citizens{{{1, 0}}};
    constexpr std::int32_t plot_food[] = {2};
    Simulation::GrowthSources sources;
    auto& food = sources.food;
    food.plot_food = plot_food;
    food.extra_per_population_q8 = 85;
    food.other_base_q8 = 2;
    Check(city.GetFoodFromPopulation(food) == 255, "population multiplies fractional extra");
    Check(city.GetFoodYield(sources, citizens) == 769, "base food components");
    food.modifier_percent_q8 = -10 * 256;
    Check(city.GetFoodYield(sources, citizens) == 693,
        "truncate the signed percentage change before adding it");
    food.modifier_percent_q8 = -110 * 256;
    Check(city.GetFoodYield(sources, citizens) == 0, "city percentage minimum");
    food.modifier_percent_q8 = 12 * 256 + 128;
    const auto inputs = GameCore::City::Growth::ResolveInputs(city, sources, citizens, standard);
    Check(inputs.food_yield_q8 == 865 && inputs.amenities == 0 && inputs.housing == 2,
        "food includes fractional percent and skips non-food penalties");
    Check(GameCore::City::Growth::GetFoodSurplus(city, inputs.food_yield_q8, standard) == -671,
        "consumption follows the yield modifier");
}

void CheckContributionChanges() {
    using Simulation::AmenitySources;
    using Simulation::HousingSources;
    const auto check_delta = [](auto& state, std::int32_t& points, auto change) {
        constexpr auto low = std::numeric_limits<std::int32_t>::min();
        constexpr auto high = std::numeric_limits<std::int32_t>::max();
        points = high;
        (state.*change)(2);
        Check(points == low + 1, "contribution adds to its own field with signed wrap");
        (state.*change)(-2);
        Check(points == high, "negative contribution restores the original amount");
        points = 0;
    };

    GameCore::City::Growth growth;
    HousingSources h;
    check_delta(h, h.water_adjustment, &HousingSources::ChangeHousingFromWaterModifier);
    check_delta(h, h.building_adjustment, &HousingSources::ChangeHousingFromBuildingsModifier);
    check_delta(h, h.improvement_adjustment, &HousingSources::ChangeHousingFromImprovementsModifier);
    check_delta(growth, growth.sources.housing.district_adjustment, &GameCore::City::Growth::ChangeHousingFromDistrictsModifer);
    check_delta(h, h.civics, &HousingSources::ChangeHousingFromCivicsModifier);
    check_delta(h, h.great_people, &HousingSources::ChangeHousingFromGreatPeopleModifier);
    check_delta(h, h.great_works, &HousingSources::ChangeHousingFromGreatWorksModifier);
    h.ChangeNoFreshWaterHousing(-1);
    Check(h.no_fresh_water_housing == 1, "water suppression increments even for a negative argument");
    h.ChangeNoFreshWaterHousing(0);
    Check(h.no_fresh_water_housing == 2, "water suppression stacks even for zero");
    h.no_fresh_water_housing = -1;
    Check(!h.GetNoFreshWaterHousing(), "negative water suppression counter is inactive");

    AmenitySources a;
    check_delta(a, a.entertainment_adjustment, &AmenitySources::ChangeAmenitiesFromEntertainmentModified);
    check_delta(a, a.civics, &AmenitySources::ChangeAmenitiesFromCivics);
    check_delta(a, a.great_people, &AmenitySources::ChangeAmenitiesFromGreatPeople);
    check_delta(a, a.city_states, &AmenitySources::ChangeAmenitiesFromCityStates);
    check_delta(a, a.religion, &AmenitySources::ChangeAmenitiesFromReligion);
    check_delta(a, a.national_parks, &AmenitySources::ChangeAmenitiesFromNationalParks);
    check_delta(a, a.improvements, &AmenitySources::ChangeAmenitiesFromImprovements);
    check_delta(a, a.governors, &AmenitySources::ChangeAmenitiesFromGovernors);
    check_delta(growth, growth.sources.amenities.districts, &GameCore::City::Growth::ChangeAmenitiesFromDistricts);
    check_delta(a, a.natural_wonders, &AmenitySources::ChangeAmenitiesFromNaturalWonders);
    check_delta(a, a.traits, &AmenitySources::ChangeAmenitiesFromTraits);
    check_delta(a, a.add_per_adjacent_luxury, &AmenitySources::ChangeAddAmenityPerAdjacentLuxury);
    const GameCore::Player::Religion player{0};
    GameCore::City::Instance record{{0, 65537}, player};
    check_delta(record.EditResources(), record.growth.amenities.extra_per_local_luxury,
                &GameCore::City::Resources::ChangeExtraAmenityModifier);
    check_delta(a, a.per_qualifying_religion,
        &AmenitySources::ChangeAmenitiesFromReligionAmenitiesFollowers);
    check_delta(a, a.minimum_followers, &AmenitySources::ChangeAmenitiesFromReligionMinimumFollowers);
    a.ChangeAddAmenityPerAdjacentLuxury(-1);
    Check(!a.GetAddAmenityPerAdjacentLuxury(), "negative luxury counter is inactive");
}

void CheckHousingSources() {
    Simulation::GrowthSources sources;
    auto& housing = sources.housing;
    Check(GameCore::City::Growth::GetHousingFromWater(housing) == 2, "dry land");
    housing.coastal_land = true;
    Check(GameCore::City::Growth::GetHousingFromWater(housing) == 3, "coast");
    housing.owner_fresh_water_bonus = true;
    Check(GameCore::City::Growth::GetHousingFromWater(housing) == 5, "owner bonus supersedes coast");
    housing.adjacent[0] = {true, false};
    housing.adjacent[1] = {true, true, true};
    housing.adjacent[2] = {false, true};
    Check(!GameCore::City::Growth::HasAqueduct(housing), "ignore incomplete, pillaged and unrelated districts");
    housing.adjacent[5] = {true, true};
    Check(GameCore::City::Growth::HasAqueduct(housing), "check all six directions");
    Check(GameCore::City::Growth::GetHousingFromWater(housing) == 7, "aqueduct boost on fresh water");
    housing.no_fresh_water_housing = true;
    Check(housing.GetNoFreshWaterHousing(), "positive water suppression counter");
    Check(GameCore::City::Growth::GetHousingFromWater(housing) == 6, "aqueduct minimum survives suppression");
    housing.adjacent[5].pillaged = true;
    Check(GameCore::City::Growth::GetHousingFromWater(housing) == 2, "suppression also skips the coast");
    housing.water_adjustment = -1;
    housing.adjacent[5].pillaged = false;
    Check(GameCore::City::Growth::GetHousingFromWater(housing) == 5, "water adjustment follows minimum");
    housing.has_plot = false;
    Check(GameCore::City::Growth::GetHousingFromWater(housing) == 0, "missing plot skips adjustment");

    const GameCore::Definition::Building_XP2 buildings[] = {
        {1, 0, true}, {-5, 0, true}, {4, 0, false}, {2, 0, true, true},
    };
    sources.buildings = buildings;
    housing.building_adjustment = -2;
    Check(GameCore::City::Growth::GetHousingFromBuildings(sources) == -1,
        "only positive intact buildings count before signed adjustment");

    Simulation::ImprovementHousing plots[] = {
        {2, 1, true}, {1, 2, true}, {5, 3, false}, {4, 3, true, true}, {0, 1, true},
    };
    housing.improvements = plots;
    housing.improvement_adjustment = 1;
    Check(GameCore::City::Growth::GetHousingFromImprovements(housing) == 2,
        "last qualifying divisor truncates the combined sum before adjustment");
    plots[1].tiles_required = 0;
    Check(GameCore::City::Growth::GetHousingFromImprovements(housing) == 4, "divisor below two skips division");

    constexpr Simulation::AppealHousingChange changes[] = {{4, 2}, {2, 1}, {-1, 0}, {-3, -1}, {-100, -2}};
    const Simulation::DistrictHousing districts[] = {
        {4, true, false, 4, changes}, {4, true, false, -2, changes},
        {0, true, false, 5, changes}, {5, false, false}, {3, true, true}, {-1, true, false},
    };
    Check(GameCore::City::Growth::AdjustHousingForAppeal(districts[0]) == 6, "first inclusive appeal threshold");
    Check(GameCore::City::Growth::AdjustHousingForAppeal(districts[1]) == 3, "negative appeal");
    Check(GameCore::City::Growth::AdjustHousingForAppeal(districts[5]) == -1, "no appeal rows");
    housing.districts = districts;
    housing.housing_per_district = 2;
    housing.district_count = 3;
    housing.district_adjustment = -1;
    Check(GameCore::City::Growth::GetHousingFromDistricts(housing) == 13,
        "per-district bonus plus complete intact districts with nonzero housing");
    housing.civics = 1;
    Check(housing.GetHousingFromCivics() == 1, "civics housing");
    housing.great_people = 2;
    Check(housing.GetHousingFromGreatPeople() == 2, "great people housing");
    housing.starting_era = 3;
    Check(housing.GetHousingFromStartingEra() == 3, "starting era housing");
    housing.great_works = 4;
    Check(housing.GetHousingFromGreatWorks() == 4, "great works housing");
    Check(GameCore::City::Growth::GetHousing(sources) == 26, "sum signed housing components before clamp");
    housing.great_works = -30;
    Check(GameCore::City::Growth::GetHousing(sources) == 0, "negative total housing clamps to zero");
    housing.great_works = std::numeric_limits<std::int32_t>::max();
    Check(GameCore::City::Growth::GetHousing(sources) == 0, "housing wraps to signed 32 bits before clamp");
}

void CheckEntertainment() {
    using namespace Simulation;
    RegionalBuilding copies[] = {
        {1, 0, 8, true, false, false},  // Absent.
        {7, 1, 7, true, false, true, false}, // No source district to extend the range.
        {6, 0, 9, true, false, true, false},
        {4, 0, INT32_MAX}, // Wrapped negative value.
        {1, INT32_MAX, 15}, // Wrapped negative range.
    };
    GameCore::Definition::Building_XP2 buildings[] = {
        {0, 1, false, false, 2, 6, copies},
        {0, -2, true, false, 1},
    };
    const DistrictEntertainment districts[] = {{-5, -1, true, false}};
    Check(buildings[0].GetEntertainmentBonusWithPower() == 2 &&
          copies[1].GetExtraRegionalRange() == 1 && copies[1].GetExtraRegionalEntertainment() == 7 &&
          districts[0].GetExtraEntertainment() == -1, "regional and local entertainment getters");
    GrowthSources sources{buildings};
    sources.amenities.district_entertainment = districts;
    const auto total = [&] { return GameCore::City::Growth::GetAmenitiesFromEntertainment(sources); };
    Check(total() == 0, "source power applies even without a district, local negative base survives");
    copies[2].pillaged = true;
    sources.amenities.fully_powered = true;
    Check(total() == -2, "regional maximum starts at zero and district extra stays signed");

    GameCore::City::BuildQueue queue;
    GameCore::Definition::Project projects[3]{};
    projects[1].while_active = 0;
    projects[2].while_active = 5;
    Check(!projects[0].GetAmenitiesWhileActive() && projects[1].GetAmenitiesWhileActive() == 0 &&
          projects[2].GetAmenitiesWhileActive() == 5, "project value preserves optional presence");
    sources.amenities.queue = &queue;
    sources.amenities.projects = projects;
    Check(total() == -2, "empty queue");
    queue.entries.push_back({{ProductionKind::unit, 2}});
    queue.entries.push_back({{ProductionKind::project, 2}});
    Check(total() == -2, "only the active project contributes");
    queue.entries.erase(queue.entries.begin());
    Check(total() == 3, "newly exposed front project contributes immediately");
    for (int index : {-1, 7, 0, 1}) {
        queue.entries.front().item.index = index;
        Check(total() == -2, "missing, invalid, unset or zero project bonus");
    }
}

void CheckAmenitySources() {
    Simulation::GrowthSources sources;
    auto& amenities = sources.amenities;
    constexpr std::int32_t luxuries[] = {2, 0, 1};
    amenities.assigned_luxuries = 1;
    amenities.local_luxury_counts = luxuries;
    amenities.extra_per_local_luxury = 2;
    Check(amenities.GetExtraAmenityModifier() == 2, "bonus per local luxury type");
    amenities.adjacent_luxury_plots = 3;
    Check(GameCore::City::Growth::GetAmenitiesFromLuxuries(amenities) == 5, "local bonus once per luxury type");
    amenities.add_per_adjacent_luxury = true;
    Check(amenities.GetAddAmenityPerAdjacentLuxury(), "positive adjacent luxury counter");
    Check(GameCore::City::Growth::GetAmenitiesFromLuxuries(amenities) == 8, "adjacency bonus counts plots");
    amenities.extra_per_local_luxury = -1;
    Check(GameCore::City::Growth::GetAmenitiesFromLuxuries(amenities) == 4, "negative local bonus skipped");

    constexpr std::int32_t followers[] = {1, 2, 6};
    amenities.followers = followers;
    amenities.religion = -1;
    amenities.per_qualifying_religion = 2;
    Check(amenities.GetAmenitiesFromReligionAmenitiesFollowers() == 2, "bonus for each qualifying religion");
    amenities.minimum_followers = 2;
    Check(amenities.GetAmenitiesFromReligionMinimumFollowers() == 2, "religion follower threshold");
    Check(GameCore::City::Growth::GetAmenitiesFromReligion(amenities) == 3, "bonus per qualifying religion");
    amenities.minimum_followers = 0;
    Check(GameCore::City::Growth::GetAmenitiesFromReligion(amenities) == -1, "zero threshold disables bonus");

    constexpr Simulation::RegionalBuilding copies[] = {
        {5}, {7, 1, 2, true}, {8, 1, 10, true}, {4, 0, 10, true, true},
    };
    const GameCore::Definition::Building_XP2 buildings[] = {
        {0, 2, true, false, 1}, {0, 5, true, true}, {0, 6, false}, {0, -1, true},
        {0, 1, false, false, 2, 6, copies}, {0, 1, true, false, 0, 6, copies},
    };
    sources.buildings = buildings;
    Check(GameCore::City::Growth::GetAmenitiesFromEntertainment(sources) == 10,
        "local two plus best in-range copy per type (five and three), using source power");
    constexpr Simulation::DistrictEntertainment districts[] = {
        {1, 1, true, false}, {-1, 1, true, false}, {5, 1, false, false}, {5, 1, true, true},
    };
    amenities.fully_powered = true;
    amenities.district_entertainment = districts;
    GameCore::City::BuildQueue queue;
    queue.entries.push_back({{Simulation::ProductionKind::project, 0}});
    GameCore::Definition::Project projects[1]{};
    projects[0].while_active = -2;
    amenities.queue = &queue;
    amenities.projects = projects;
    Check(GameCore::City::Growth::GetAmenitiesFromEntertainment(sources) == 12,
        "powered local building, district base and extra, signed active project");
    amenities.entertainment_adjustment = 1;
    Check(amenities.GetAmenitiesFromEntertainmentModified() == 1, "entertainment adjustment amenities");
    amenities.civics = 2;
    Check(amenities.GetAmenitiesFromCivics() == 2, "civics amenities");
    amenities.great_people = 3;
    Check(amenities.GetAmenitiesFromGreatPeople() == 3, "great people amenities");
    amenities.city_states = 4;
    Check(amenities.GetAmenitiesFromCityStates() == 4, "city states amenities");
    amenities.national_parks = 5;
    Check(amenities.GetAmenitiesFromNationalParks() == 5, "national parks amenities");
    amenities.starting_era = 6;
    Check(amenities.GetAmenitiesFromStartingEra() == 6, "starting era amenities");
    amenities.improvements = 7;
    Check(amenities.GetAmenitiesFromImprovements() == 7, "improvements amenities");
    amenities.governors = 8;
    Check(amenities.GetAmenitiesFromGovernors() == 8, "governors amenities");
    amenities.districts = 9;
    Check(amenities.GetAmenitiesFromDistricts() == 9, "districts amenities");
    amenities.natural_wonders = 10;
    Check(amenities.GetAmenitiesFromNaturalWonders() == 10, "natural wonders amenities");
    amenities.traits = 11;
    Check(amenities.GetAmenitiesFromTraits() == 11, "traits amenities");
    amenities.war_weariness = 3;
    amenities.bankruptcy = 2;
    Check(GameCore::City::Growth::GetAmenities(sources, standard) == 76, "net amenities before citizen demand");
    amenities.war_weariness = 80;
    Check(GameCore::City::Growth::GetAmenities(sources, standard) == -1, "losses can make amenities negative");
    constexpr Simulation::Economic disabled{100, false};
    Check(!disabled.AmenitiesEnabled() && GameCore::City::Growth::GetAmenities(sources, disabled) == 0 &&
            disabled.GetAmenitiesNeeded(5) == 0, "capability disables supply and demand");
    Check(GameCore::City::Growth::GetHappiness({5, 0}, -8, disabled) == Simulation::Happiness::Content,
        "disabled amenities ignore resolved supply as well as demand");
}

void CheckGrowthBuildingDefinition() {
    GameCore::Definition::Building_XP2 row;
    row.pillaged = true;
    Check(!row.GetResourceTypeConvertedToPowerReference() && !row.IsPillage(),
          "local damage and the pillage flag are independent");
    auto fuel = PlotRows::resource({0x1234, 7, "strategic"});
    row.resource_converted_to_power = &fuel;
    row.building_type_hash = 0xf0000001u;
    row.cost_per_sea_level = -53;
    row.cost_per_tile = 17;
    row.required_power = INT32_MIN;
    Check(row.GetResourceTypeConvertedToPowerReference() == &fuel &&
          row.GetBuildingTypeHash() == 0xf0000001u && row.GetTypeHash() == row.GetBuildingTypeHash(),
          "power resource identity and shared building hash");
    Check(row.GetCostMultiplierPerSeaLevel() == -53 && row.GetCostMultiplierPerTile() == 17 &&
          row.GetRequiredPower() == INT32_MIN, "signed building costs and power");
    for (unsigned bits = 0; bits < 64; ++bits) {
        row.blocks_coastal_flooding = bits & 1;
        row.bridge = bits & 2;
        row.canal_wonder = bits & 4;
        row.nuclear_reactor = bits & 8;
        row.pillage = bits & 16;
        row.prevents_floods = bits & 32;
        Check(row.IsBlocksCoastalFlooding() == row.blocks_coastal_flooding &&
              row.IsBridge() == row.bridge && row.IsCanalWonder() == row.canal_wonder &&
              row.IsNuclearReactor() == row.nuclear_reactor && row.IsPillage() == row.pillage &&
              row.IsPreventsFloods() == row.prevents_floods, "independent expansion building flags");
    }
}

void CheckProjectDefinition() {
    using namespace GameCore::Definition;
    Simulation::ProjectDefinition row;
    row.type = "PROJECT_TEST";
    row.hash = 0xff001234u;
    row.cost = -81;
    row.parameter = INT32_MAX;
    row.while_active = -1;
    row.short_name = "LOC_TEST";
    row.cost_progression_model_hash = 0xabcd0123u;
    row.collection_index = 0x80000003u;
    Check(row.GetCollectionIndex() == 0x80000003u && row.GetTypeHash() == 0xff001234u &&
          row.GetProjectTypeHash() == row.GetTypeHash(), "project identifiers preserve all bits");
    Check(row.GetTypeName() == row.type.c_str() && row.GetProjectType() == row.GetTypeName() &&
          row.GetShortName() == row.short_name.c_str(), "borrow the correct project strings");
    Check(row.GetCost() == -81 && row.GetCostProgressionModelHash() == 0xabcd0123u &&
          row.GetCostProgressionParam1() == INT32_MAX, "project cost fields");
    Check(!row.GetMaxPlayerInstances(), "no player limit");
    row.player_limit = 0;
    const auto limit = row.GetMaxPlayerInstances();
    row.player_limit = -3;
    Check(limit == 0 && row.GetMaxPlayerInstances() == -3 && row.GetAmenitiesWhileActive() == -1,
          "independent optional project fields with value semantics");
    for (unsigned bits = 0; bits < 8; ++bits) {
        row.outer_repair = bits & 1;
        row.space_race = bits & 2;
        row.unlocks_from_effect = bits & 4;
        Check(row.IsOuterDefenseRepair() == row.outer_repair && row.IsSpaceRace() == row.space_race &&
              row.IsUnlocksFromEffect() == row.unlocks_from_effect, "independent base project flags");
    }
    Check(!row.GetPrereqTechReference() && !row.GetPrereqCivicReference() &&
          !row.GetPrereqDistrictReference() && !row.GetPrereqResourceReference() &&
          !row.GetRequiredBuildingReference(), "unresolved project references");
    const Technology tech{25};
    const Civic civic{12};
    const District district{};
    const auto resource = PlotRows::resource({13, 27, "bonus"});
    const Building building{};
    row.prereq_tech = &tech;
    row.prereq_civic = &civic;
    row.prereq_district = &district;
    row.prereq_resource = &resource;
    row.required_building_reference = &building;
    Check(row.GetPrereqTechReference() == &tech && row.GetPrereqCivicReference() == &civic &&
          row.GetPrereqDistrictReference() == &district && row.GetPrereqResourceReference() == &resource &&
          row.GetRequiredBuildingReference() == &building, "resolved project references preserve identity");
    const auto& points = row.GetGreatPersonPointsReference();
    const auto& projects = row.GetPrereqProjectCollectionReference();
    const auto& conversions = row.GetYieldConversionsCollectionReference();
    const Project_GreatPersonPoint point{};
    const ProjectPrereq prereq{};
    const Project_YieldConversion conversion{};
    row.great_person_points.m_Items = {&point};
    row.prereq_projects.m_Items = {nullptr, &prereq};
    row.yield_conversions.m_Items = {&conversion};
    Check(&points == &row.great_person_points && points.At(0) == &point &&
          &projects == &row.prereq_projects && projects.At(1) == &prereq &&
          &conversions == &row.yield_conversions && conversions.At(0) == &conversion,
          "project collections are returned by reference");
}

void CheckGrowthPlots() {
    using namespace Simulation;
    constexpr std::uint32_t luxury = 0xa9f06a65;
    const Simulation::Map::LiveCityMap map{10, 8, true, false};
    GameCore::AI::ValueManager defs{};
    defs.resources = PlotRows::resources({{123, luxury, "luxury"}, {111, luxury, "luxury"}, {222, 42, "bonus"}});
    defs.conditions = {PlotYield::Condition{111, true}};
    GameCore::Map::Improvement::Yields rules{map, defs};
    PlotYield::Player owner;
    owner.unlocked = {true, false, true};
    rules.players.slots[0] = {0, &owner};
    const GameCore::Player::Religion player{0};
    GameCore::City::Instance record{{0, 65537}, player};
    record.identity.location = {0, 4};
    rules.cities = {{record.key}, {{1, 65537}}, {{0, 65538}}};
    std::vector<GameCore::Map::Plot::CityAttributes> plots(map.GetPlotCount());
    constexpr ImprovementHousingRule improvements[]{{3, 1}, {1, 2}, {0, 1}};
    const GrowthPlots area{record, rules, plots, improvements};
    defs.resources[1].collection_index = 42;
    defs.resources[2].collection_index = 0x80000000u;
    Check(area.size() == 3 && area.GetCount() == 3 && area.At(0) == &defs.resources.front() &&
          area.At(2) == &defs.resources.back() && !area.At(3) && !area.At(UINT32_MAX),
          "resource access uses unsigned bounds");
    Check(area.FindIndex(1) == 42 && area.FindIndex(111) == 42 &&
          area.FindIndex(222) == INT32_MIN && area.FindIndex(400) == -1,
          "resource index comes from the selected row, including signed result and missing key");
    Check(&area.GetCity() == &record, "growth refers to the original city");
    Check(improvements[1].GetHousing() == 1 && improvements[1].GetTilesRequired() == 2,
        "distinct housing and divisor fields");
    Check(area.GetResourceClassTypeHash(defs.resources[0]) == luxury &&
          area.FindResource(2) == &defs.resources[2] && area.FindResource(111) == &defs.resources[1] &&
          !area.FindResource(400), "resource index, type hash and missing definition");

    const auto plot = [&](int i) {
        return FoundCity::CityHexspace::GetPlotFromCityIndex(map, record, i);
    };
    const auto place = [&](int i, int resource, int improvement, WorkerCityID working) {
        const auto index = plot(i)->index;
        auto& tile = rules.plots.at(index);
        tile.resource = resource;
        tile.improvement = improvement;
        plots[index].owner = working.owner;
        plots[index].SetWorkingCity(working.owner, working.id);
    };
    place(0, 0, 0, record.key);
    place(1, 0, 1, record.key);
    place(2, 1, 0, {1, record.key.id}); // Same city ID under another owner.
    place(3, 0, 0, record.key);
    rules.plots[plot(3)->index].pillaged = true;
    place(5, 1, 0, {0, 65538}); // Across the wrapping seam.
    place(6, 2, 0, {-1, UINT32_MAX});
    place(7, 1, -1, record.key);
    place(8, 0, 2, record.key);
    Check(plot(5)->location.x == 9, "wrapped fixture");
    plots[plot(2)->index].working->owner = 0; // Owner comes from the plot.
    Check(area.GetWorkingCity(plots[plot(2)->index]) == WorkerCityID{1, 65537} &&
          area.GetWorkingCity(plot(2)->location) == &rules.cities[1],
          "working city resolves through plot owner and player city slot");
    Check(!area.GetWorkingCity(PlotCoord{0, -1}) && !area.GetWorkingCity(plot(6)->location),
        "missing plot and invalid city component");
    Check(area.GetResourceType(rules.plots.at(plot(4)->index)) == -1,
        "sign extension preserves absent resource");
    std::int32_t count = 0;
    const AdjacentLuxuryVisitor visit{count, area};
    visit(nullptr);
    visit(plot(4));
    visit(plot(6));
    Check(count == 0, "missing plots, absent resources and other classes leave count unchanged");
    visit(plot(2));
    visit(plot(3));
    visit(plot(5));
    Check(count == 3, "adjacency ignores visibility, pillage and working city");
    Check(area.CountLocalResourceTypes(0, false) == 4 && area.CountLocalResourceTypes(0, true) == 3,
        "improved local count excludes pillage");
    Check(!area.CountLocalResourceTypes(1, false) && !area.CountLocalResourceTypes(-1, false),
        "hidden resource and empty plots never count");

    auto& housing = record.growth.housing;
    housing.area = &area;
    Check(GameCore::City::Growth::GetHousingFromImprovements(housing) == 2,
        "both owner and ID must match, last positive rule divides the combined four points");
    auto& amenities = record.growth.amenities;
    amenities.area = &area;
    amenities.ChangeAddAmenityPerAdjacentLuxury(2);
    record.EditResources().ChangeExtraAmenityModifier(3);
    Check(GameCore::City::Growth::GetAmenitiesFromLuxuries(amenities) == 7,
        "four adjacent plots and one local luxury type, excluding the center from the ring");
    owner.unlocked[1] = true;
    Check(area.CountLocalResourceTypes(1, false) == 2 && area.CountLocalResourceTypes(1, true) == 1,
        "local count checks only working city ID and needs any intact improvement");
    Check(GameCore::City::Growth::GetAmenitiesFromLuxuries(amenities) == 10, "newly visible luxury type");
    rules.plots[plot(1)->index].pillaged = true;
    rules.plots[plot(2)->index].pillaged = true;
    Check(GameCore::City::Growth::GetHousingFromImprovements(housing) == 3 &&
          GameCore::City::Growth::GetAmenitiesFromLuxuries(amenities) == 7, "live pillage removes the last divisor and one type");
    const GrowthPlots missing{record, rules, plots};
    housing.area = &missing;
    CheckThrows<std::invalid_argument>([&] { (void)GameCore::City::Growth::GetHousingFromImprovements(housing); },
        "missing housing rule");
    rules.plots[plot(5)->index].resource = 999;
    Check(GameCore::City::Growth::GetAmenities(record.growth, Economic{100, false}) == 0,
        "disabled amenities skip invalid map inputs");
    CheckThrows<std::invalid_argument>([&] { visit(plot(5)); }, "missing adjacent resource definition");
}

void CheckLiveAmenities() {
    using namespace Simulation;
    constexpr std::uint32_t id = 65537;
    GameCore::Player::Diplomacy weariness;
    for (const auto& row : std::array<GameCore::Player::CityWarWeariness, 3>{{{id, 4}, {1, 90}, {id, -1}}})
        weariness.EditAllocatedWeariness().push_back(row);
    Check(weariness.GetCityWarWeariness(id) == 3 && !weariness.GetCityWarWeariness(7),
        "signed duplicate rows, full city ID and no matches");
    weariness.EditAllocatedWeariness().push_back({id, std::numeric_limits<std::int32_t>::max()});
    Check(weariness.GetCityWarWeariness(id) == std::numeric_limits<std::int32_t>::min() + 2,
        "city weariness wraps before subtraction");
    weariness.EditAllocatedWeariness().resize(3);

    const GameCore::Definition::Resource definitions[]{PlotRows::resource({.class_name = "RESOURCECLASS_LUXURY", .happiness = 4})};
    GameCore::Player::Resources resources{definitions};
    GameCore::Player::Treasury treasury{0};
    GameCore::City::Religion faith;
    faith.entries = {{GameCore::ReligionTypes(5), 2, {}, false}, {GameCore::ReligionTypes(0), 7, {}, false}, {GameCore::ReligionTypes(3), 1, {}, false}};
    constexpr std::int32_t types[]{3, 5, 7};
    LuxuryCity cities[]{{id, 4}};
    auto& sources = cities[0].sources;
    auto& amenities = sources.amenities;
    amenities.city_id = id;
    amenities.resources = &resources;
    amenities.treasury = &treasury;
    amenities.diplomacy = &weariness;
    amenities.faith = &faith;
    amenities.religion_types = types;
    amenities.war_weariness = amenities.bankruptcy = amenities.assigned_luxuries = 99;
    amenities.ChangeAmenitiesFromReligionMinimumFollowers(2);
    amenities.ChangeAmenitiesFromReligionAmenitiesFollowers(3);
    Check(GameCore::City::Growth::GetAmenitiesLostFromWarWeariness(amenities) == 3 &&
          GameCore::City::Growth::GetAmenitiesFromReligion(amenities) == 3 &&
          GameCore::City::Growth::GetAmenities(sources, standard) == 0,
          "live losses and followers replace isolated inputs, only listed religions count");
    resources.Stock()[0].amounts[0] = 1;
    resources.AllocateLuxuries(cities, standard);
    treasury.SetGoldBalance(-256);
    Check(treasury.ApplyBankruptcyPenalties() == 0 && treasury.GetBankruptcyAmenities() == 1,
        "bankruptcy without a disband");
    faith.entries[2].m_iFollowers = 2;
    weariness.EditAllocatedWeariness().clear();
    Check(GameCore::City::Growth::GetAmenitiesFromLuxuries(amenities) == 1 &&
          GameCore::City::Growth::GetAmenities(sources, standard) == 6, "allocation plus two faith bonuses less bankruptcy");
    resources.AllocateLuxuries({}, standard);
    Check(GameCore::City::Growth::GetAmenities(sources, standard) == 5, "cleared allocation takes effect immediately");
    City city{4, 0};
    sources.housing.ChangeHousingFromCivicsModifier(5);
    sources.food.other_base_q8 = 9 * 256;
    const auto inputs = GameCore::City::Growth::ResolveInputs(city, sources, {}, standard);
    Check(inputs.housing == 7 && inputs.amenities == 5 && GameCore::City::Growth::GetAmenitiesNeeded(city, standard) == 2,
        "live contributions feed growth inputs");
    GameCore::City::Growth::DoCityGrowth(city, inputs, standard);
    Check(city.growth.GetFood() == 281, "Happy city gains Q8 surplus with no occupation adjustment");
    city.ChangePopulation(1);
    Check(GameCore::City::Growth::GetAmenitiesNeeded(city, standard) == 3 &&
          GameCore::City::Growth::GetAmenitiesNeeded(city, Economic{100, false}) == 0,
          "amenity demand uses current population and capability");
}

void CheckArchivedGrowthSources() {
    GameCore::Definition::Building_XP2 buildings[] = {{1, 2, true}, {2, 0, false}};  // Palace and Granary.
    Simulation::GrowthSources capital{buildings};
    capital.housing.fresh_water = true;
    Check(GameCore::City::Growth::GetHousingFromBuildings(capital) == 1 && GameCore::City::Growth::GetHousing(capital) == 6,
        "Granary fixture before completion");
    buildings[1].present = true;
    Check(GameCore::City::Growth::GetHousingFromBuildings(capital) == 3 && GameCore::City::Growth::GetHousing(capital) == 8,
        "Granary fixture after completion");
    Simulation::City city{2, 767};
    const Simulation::GrowthInputs inputs{1792, GameCore::City::Growth::GetHousing(capital),
        GameCore::City::Growth::GetAmenities(capital, standard)};
    Check(GameCore::City::Growth::GetHousingGrowthModifier(city, inputs.housing, standard) == 256,
        "Granary housing modifier");
    GameCore::City::Growth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 2 && city.growth.GetFood() == 1535, "Granary second round");

    buildings[1].present = false;
    Simulation::GrowthSources second_city;
    for (const auto assigned : {1, 2}) {
        capital.amenities.assigned_luxuries = assigned;
        second_city.amenities.assigned_luxuries = assigned;
        Check(GameCore::City::Growth::GetAmenitiesFromLuxuries(capital.amenities) == assigned &&
                GameCore::City::Growth::GetAmenities(capital, standard) == assigned + 2 &&
                GameCore::City::Growth::GetAmenities(second_city, standard) == assigned,
            "Tobacco plantation changes both cities' assigned amenities");
    }
}

void CheckHousingSurplusReduction() {
    Check(standard.GetHousingSurplusReduction(-5) == 0, "five over housing prevents growth");
    Check(standard.GetHousingSurplusReduction(-4) == 64, "four over housing quarters growth");
    Check(standard.GetHousingSurplusReduction(0) == 64, "no free housing quarters growth");
    Check(standard.GetHousingSurplusReduction(1) == 128, "one free housing halves growth");
    Check(standard.GetHousingSurplusReduction(2) == 256, "two free housing gives full growth");
}

void CheckAmenities() {
    using Simulation::Happiness;
    Check(standard.GetAmenitiesNeeded(1) == 1, "first citizen needs an amenity");
    Check(standard.GetAmenitiesNeeded(2) == 1, "second citizen shares an amenity");
    Check(standard.GetAmenitiesNeeded(3) == 2, "odd population rounds up");
    Check(standard.GetAmenitiesNeeded(0) == 0 && standard.GetAmenitiesNeeded(-12) == 0 &&
          standard.GetAmenitiesNeeded(1001) == 501 && standard.GetAmenitiesNeeded(INT32_MAX - 1) == 1073741823 &&
          standard.GetAmenitiesNeeded(INT32_MAX) == 0 && Simulation::Economic{100, false}.GetAmenitiesNeeded(1001) == 0,
          "amenity demand wraps before division and clamps at zero");

    struct Band {
        std::int32_t first, last;
        Happiness level;
        std::int32_t percent;
    };
    constexpr Band cases[] = {
        {-100, -7, Happiness::Revolt, -100},
        {-6, -5, Happiness::Unrest, -100},
        {-4, -3, Happiness::Unhappy, -30},
        {-2, -1, Happiness::Displeased, -15},
        {0, 2, Happiness::Content, 0},
        {3, 4, Happiness::Happy, 10},
        {5, 100, Happiness::Ecstatic, 20},
    };
    for (const auto& band : cases) {
        Check(standard.GetHappinessFromSurplusAmenities(band.first) == band.level,
            "lower end of happiness band");
        Check(standard.GetHappinessFromSurplusAmenities(band.last) == band.level,
            "upper end of happiness band");
        Check(standard.GetHappinessGrowthModifier(band.level) == band.percent * 256,
            "happiness modifier counts Q8 percentage points");
    }
    Check(standard.GetHappinessGrowthModifier(Happiness::None) == 0, "missing happiness definition");
    const Simulation::City city{5, 0};
    Check(GameCore::City::Growth::GetHappiness(city, -2, standard) == Happiness::Unrest,
        "net amenities can be negative");
    Check(GameCore::City::Growth::GetHappinessGrowthModifier(city, 6, standard) == 2560,
        "surplus of three amenities is Happy");
}

void CheckGrowthRates() {
    GameCore::Configuration::Game::Instance config;
    constexpr std::uint32_t ancient = 0x18008, modern = 0x4000;
    config.eras = {{ancient, 0}, {modern, 5}, {0x10000, 6}};
    config.start_eras = {{modern, 1500}, {ancient, -4000}};
    const int values[] = {0, -10};
    Simulation::GrowthRates rates{config, values};
    Check(rates.size() == 2 && rates.GetCount() == 2 &&
          rates.At(0) == &config.start_eras.front() && rates.At(1) == &config.start_eras.back() &&
          !rates.At(2) && !rates.At(UINT32_MAX) && !rates.At(ancient),
          "start era catalog uses bounded positions only");
    Check(rates.FindStartEra(0) == values && rates.FindStartEra(ancient) == values + 1 &&
          !rates.FindStartEra(2), "start era index, hash and absent row");
    config.start_era = 0;
    Check(rates.GetGrowthRate() == 0, "zero growth rate is valid");
    config.start_era = modern;
    Check(rates.GetGrowthRate() == -10, "resolved era position takes precedence over the start era hash");
    Simulation::GrowthInputs inputs{0, 3, 1, 25600, 2, 75, &rates};
    Check(GameCore::City::Growth::GetOtherGrowthModifier(inputs) == -24, "live negative rate overrides supplied percent");
    config.start_era = 2;
    Check(rates.GetGrowthRate() == 1 && GameCore::City::Growth::GetOtherGrowthModifier(inputs) == 4,
          "absent start era defaults to one percent");
    config.start_era = 0x9876;
    Check(rates.GetGrowthRate() == 1, "unresolved configured era");
    config.start_era = 1;
    CheckThrows<std::invalid_argument>([&] { (void)Simulation::GrowthRates{config, {}}.GetGrowthRate(); },
        "present row requires its growth column");

    Simulation::City city{1, 0};
    city.growth.ChangeOtherGrowthModifier(-10);
    Check(city.growth.other_growth_q8 == -10 &&
          GameCore::City::Growth::GetOverallGrowthModifier(city, inputs, standard) == 222,
          "stored and external city adjustments compose with live era growth");
    city.growth.ChangeOtherGrowthModifier(INT32_MIN);
    Check(city.growth.other_growth_q8 == INT32_MAX - 9, "stored growth adjustment wraps");
    inputs = {0, 3, 1, 25600, INT32_MAX, 1};
    Check(GameCore::City::Growth::GetOtherGrowthModifier(inputs) == INT32_MIN + 1, "era and adjustment wrap");
    inputs.start_era_growth_percent = 0;
    Check(GameCore::City::Growth::GetOverallGrowthModifier({1, 0}, inputs, standard) == 0,
          "negative wrapped additive modifier clamps before housing");
    inputs = {0, 3, 1, 25600, 0, 838860800};
    Check(GameCore::City::Growth::GetOtherGrowthModifier(inputs) == INT32_MIN, "whole float rate shifts to signed Q8");
}

void CheckGrowthModifiers() {
    Check(GameCore::City::Growth::GetOccupationGrowthModifier() == 0 &&
          GameCore::City::Growth::GetOccupationGrowthModifier(1.5f) == 384 &&
          GameCore::City::Growth::GetOccupationGrowthModifier(-0.1f) == -26 &&
          GameCore::City::Growth::GetOccupationGrowthModifier(-0x1p-30f) == -256,
          "occupation parameter is a Q8 fraction with a masked low byte");
    const Simulation::City city{2, 0};
    Check(GameCore::City::Growth::GetHousingGrowthModifier(city, -5, standard) == 64,
        "housing is clamped to zero before subtracting population");
    Check(GameCore::City::Growth::GetHousingGrowthModifier(city, 3, standard) == 128,
        "housing uses the current population");
    Check(GameCore::City::Growth::GetLoyaltyLevel(-1) == -1 && GameCore::City::Growth::GetLoyaltyLevel(0) == 0
        && GameCore::City::Growth::GetLoyaltyLevel(26 * 256 - 1) == 0 && GameCore::City::Growth::GetLoyaltyLevel(26 * 256) == 1
        && GameCore::City::Growth::GetLoyaltyLevel(51 * 256) == 2 && GameCore::City::Growth::GetLoyaltyLevel(76 * 256) == 3
        && GameCore::City::Growth::GetLoyaltyLevel(101 * 256 - 1) == 3 && GameCore::City::Growth::GetLoyaltyLevel(101 * 256) == -1,
        "whole loyalty selects the first inclusive stock level");
    Check(GameCore::City::Growth::GetLoyaltyGrowthModifier(-1) == 256, "no loyalty level gives full growth");
    Check(GameCore::City::Growth::GetLoyaltyGrowthModifier(26 * 256 - 1) == 0, "25 fractional loyalty");
    Check(GameCore::City::Growth::GetLoyaltyGrowthModifier(26 * 256) == 64, "26 loyalty");
    Check(GameCore::City::Growth::GetLoyaltyGrowthModifier(51 * 256 - 1) == 64, "50 fractional loyalty");
    Check(GameCore::City::Growth::GetLoyaltyGrowthModifier(51 * 256) == 192, "51 loyalty");
    Check(GameCore::City::Growth::GetLoyaltyGrowthModifier(76 * 256 - 1) == 192, "75 fractional loyalty");
    Check(GameCore::City::Growth::GetLoyaltyGrowthModifier(76 * 256) == 256, "76 loyalty");

    Simulation::GrowthInputs inputs{0, 4, 0};
    Check(GameCore::City::Growth::GetOverallGrowthModifier(city, inputs, standard) == 218,
        "minus 15 percent divides toward zero");
    inputs.amenities = -2;
    Check(GameCore::City::Growth::GetOverallGrowthModifier(city, inputs, standard) == 180,
        "minus 30 percent divides toward zero");
    inputs.amenities = 6;
    Check(GameCore::City::Growth::GetOverallGrowthModifier(city, inputs, standard) == 307,
        "plus 20 percent loses the fractional Q8 remainder");
    inputs.amenities = -4;
    inputs.city_modifier_q8 = 13;
    inputs.start_era_growth_percent = 10;
    Check(GameCore::City::Growth::GetOtherGrowthModifier(inputs) == 38, "city and starting era add separately");
    Check(GameCore::City::Growth::GetOverallGrowthModifier(city, inputs, standard) == 38,
        "other bonuses still apply at minus 100 percent happiness");
    inputs.start_era_growth_percent = -10;
    Check(GameCore::City::Growth::GetOtherGrowthModifier(inputs) == -13, "float conversion floors a negative rate");
    Check(GameCore::City::Growth::GetOverallGrowthModifier(city, inputs, standard) == 0,
        "negative total growth is clamped to zero");

    inputs = {1793, 2, 4, 75 * 256, 13};
    // A factor of 294 becomes 73 after housing, then 54 after loyalty.
    Check(GameCore::City::Growth::GetOverallGrowthModifier(city, inputs, standard) == 54,
        "each multiplication discards its own low bits, housing first");
}

void CheckGrowthForecasts() {
    const Simulation::City city{1, 0};
    Simulation::GrowthInputs inputs{4 * food_unit, 3, 1};
    Check(GameCore::City::Growth::GetTurnsUntilGrowth(city, inputs, standard) == 8, "ceil 7.5 turns");
    Check(GameCore::City::Growth::GetTurnsUntilGrowth(city, inputs, online) == 4, "forecast uses scaled threshold");
    inputs.housing = 2;
    Check(GameCore::City::Growth::GetTurnsUntilGrowth(city, inputs, standard) == 15, "forecast applies housing");
    inputs.food_yield_q8 = 2 * food_unit + 1;
    Check(GameCore::City::Growth::GetTurnsUntilGrowth(city, inputs, standard) == -1,
        "rounded zero change has no growth forecast");
    inputs.food_yield_q8 = 2 * food_unit;
    Check(GameCore::City::Growth::GetTurnsUntilGrowth(city, inputs, standard) == -1, "zero surplus");
    inputs.food_yield_q8 = 0;
    Check(GameCore::City::Growth::GetTurnsUntilGrowth(city, inputs, standard) == -1, "deficit");
    inputs = {4 * food_unit, 3, 1};
    Check(GameCore::City::Growth::GetTurnsUntilGrowth({1, 3839}, inputs, standard) == 0,
        "one Q8 tick over 512 rounds to zero before taking the ceiling");
    Check(GameCore::City::Growth::GetTurnsUntilGrowth({1, 3838}, inputs, standard) == 1,
        "two Q8 ticks over 512 retain a fractional turn");
    Check(city.population == 1 && city.growth.GetFood() == 0, "forecast preserves the city");

    Check(GameCore::City::Growth::GetTurnsUntilStarvation(city, 0, standard) == -1, "population one cannot starve");
    Check(GameCore::City::Growth::GetTurnsUntilStarvation({2, 0}, 4 * food_unit, standard) == -1,
        "no starvation without a deficit");
    Check(GameCore::City::Growth::GetTurnsUntilStarvation({2, 0}, 2 * food_unit, standard) == 1,
        "empty food store gives one turn");
    Check(GameCore::City::Growth::GetTurnsUntilStarvation({2, 513}, 2 * food_unit, standard) == 1,
        "starvation also truncates a sub-Q8 remainder");
    Check(GameCore::City::Growth::GetTurnsUntilStarvation({2, 514}, 2 * food_unit, standard) == 2,
        "starvation rounds a Q8 remainder up");

    Simulation::City depleted{2, 512};
    Check(GameCore::City::Growth::GetTurnsUntilStarvation(depleted, 512, standard) == 1,
        "starvation estimate counts the turn that reaches zero food");
    GameCore::City::Growth::DoCityGrowth(depleted, {512, 4, 1}, standard);
    Check(depleted.population == 2 && depleted.growth.GetFood() == 0,
        "an exact deficit empties the food store without removing a citizen");
}

void CheckCityGrowth() {
    // Neutral modifiers and query values from the archived city production batch.
    Simulation::City city{1, 0};
    const GameCore::Definition::Building_XP2 palace[] = {{1, 2, true}};
    Simulation::GrowthSources sources{palace};
    sources.housing.fresh_water = true;
    Simulation::GrowthInputs inputs{1024, GameCore::City::Growth::GetHousing(sources),
        GameCore::City::Growth::GetAmenities(sources, standard)};
    Check(inputs.housing == 6 && inputs.amenities == 2, "city batch housing and amenities");
    Check(GameCore::City::Growth::GetFoodSurplus(city, inputs.food_yield_q8, standard) == 512,
        "city batch surplus");
    Check(GameCore::City::Growth::GetHappiness(city, inputs.amenities, standard) == Simulation::Happiness::Content,
        "city batch happiness");
    Check(GameCore::City::Growth::GetHappinessGrowthModifier(city, inputs.amenities, standard) == 0 &&
            GameCore::City::Growth::GetHousingGrowthModifier(city, inputs.housing, standard) == 256 &&
            GameCore::City::Growth::GetLoyaltyGrowthModifier(inputs.loyalty_q8) == 256,
        "city batch component modifiers");
    Check(GameCore::City::Growth::GetOverallGrowthModifier(city, inputs, standard) == 256, "city batch factor");
    GameCore::City::Growth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 1 && city.growth.GetFood() == 512, "city batch food and population");

    city = {2, 6100};
    inputs = {1793, 2, 4, 75 * 256, 13};
    GameCore::City::Growth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 3 && city.growth.GetFood() == 118,
        "769 surplus scaled by 54 gives 162 before threshold and carryover");
    Check(GameCore::City::Growth::GetOverallGrowthModifier(city, inputs, standard) == 50,
        "new citizen increases amenity demand for the next step");

    city = {2, 6144};
    inputs = {4 * food_unit, 0, 0, 0, std::numeric_limits<std::int32_t>::max()};
    GameCore::City::Growth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 3 && city.growth.GetFood() == 0,
        "zero surplus skips modifier calculation but still processes an exact threshold");
    inputs.food_yield_q8 = 5 * food_unit - 1;
    GameCore::City::Growth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 2 && city.growth.GetFood() == 5887,
        "deficit skips modifiers and applies the full fractional loss on starvation");

    inputs.food_yield_q8 = 5 * food_unit;
    GameCore::City::Growth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 2 && city.growth.GetFood() == 5887,
        "wrapped growth modifier clamps to zero");
    inputs = {5 * food_unit, 4, 1, 0};
    GameCore::City::Growth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 2 && city.growth.GetFood() == 5887,
        "low loyalty can prevent positive growth");

    city = {5, 7};
    inputs = {13 * food_unit, 0, 20};
    GameCore::City::Growth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 5 && city.growth.GetFood() == 7,
        "a five-housing deficit prevents even ecstatic growth");
    inputs.food_yield_q8 = 9 * food_unit;
    GameCore::City::Growth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 4 && city.growth.GetFood() == 43 * food_unit,
        "housing and amenities have no effect on a food deficit");
}

void CheckGrowthNotifications() {
    using namespace Simulation;
    using Notice = GrowthNotification;
    using Notices = std::vector<Notice>;
    City city{1, 0};
    GrowthInputs inputs{511, 2, 0};
    Notices notices;
    GrowthTurn turn{.turn = 3, .city = {4, 99}};
    auto& growth = city.growth;
    Check(growth.last_starving == INT32_MIN && growth.last_food_focus == INT32_MIN &&
          growth.last_housing == INT32_MIN && growth.last_low_amenities == INT32_MIN,
          "new notification clocks start at the signed minimum");
    turn.notify = [&](WorkerCityID id, Notice type) {
        Check(id == turn.city, "notification targets the owner and full city ID");
        const auto last = type == Notice::starving ? growth.last_starving :
            type == Notice::food_focus ? growth.last_food_focus :
            type == Notice::housing ? growth.last_housing : growth.last_low_amenities;
        Check(last == turn.turn, "notification time is written before dispatch");
        notices.push_back(type);
    };
    const auto run = [&](int now) {
        notices.clear();
        turn.turn = now;
        GameCore::City::Growth::DoCityGrowth(city, inputs, standard, nullptr, turn);
    };
    run(3);
    Check(notices == Notices{Notice::starving, Notice::housing, Notice::low_amenities} &&
          growth.GetFood() == 0, "negative change at minimum population still warns in order");
    inputs.food_yield_q8 = 512;
    run(4);
    Check(notices == Notices{Notice::food_focus}, "starvation and food focus have independent clocks");
    run(12);
    Check(notices.empty(), "cooldown suppresses all three checks");
    run(13);
    Check(notices == Notices{Notice::housing, Notice::low_amenities}, "ten turns is inclusive");
    turn.food_favored = true;
    run(14);
    Check(notices.empty() && growth.last_food_focus == 4, "favored food suppresses the focus request");
    turn.food_favored = false;
    inputs = {513, 3, 1, 0};
    run(15);
    Check(notices == Notices{Notice::food_focus}, "positive surplus reduced to zero asks for food focus");
    inputs = {511, 3, 1};
    run(16);
    Check(notices == Notices{Notice::starving}, "recovery does not reset the starvation clock");

    WorkerYield food[] = {{1}, {7, true}};
    GameCore::City::Citizens citizens;
    PopulationEffects effects{citizens, {.yields = food, .food_index = 7}};
    notices.clear();
    turn.turn = 25;
    GameCore::City::Growth::DoCityGrowth(city, {512, 3, 1}, standard, &effects, turn);
    Check(notices.empty(), "worker focus uses food type, independent of definition order");
    food[1].favored = false;
    GameCore::City::Growth::DoCityGrowth(city, {512, 3, -3}, Economic{100, false}, &effects, turn);
    Check(notices == Notices{Notice::food_focus}, "live focus changed and amenities disabled");

    city = {2, 24 * food_unit};
    inputs = {4 * food_unit, 4, 1};
    run(29);
    Check(city.population == 3 && notices == Notices{Notice::food_focus, Notice::housing, Notice::low_amenities},
          "zero change still asks for food focus when stored food triggers growth");
    city = {2, 24 * food_unit - 1};
    inputs = {4 * food_unit + 1, 4, 1};
    run(30);
    Check(city.population == 3 && notices == Notices{Notice::housing, Notice::low_amenities},
          "post-growth housing and demand see the new population");
    turn.turn = 40;
    int stage = 0;
    turn.notify = [&](WorkerCityID, Notice type) {
        if (type == Notice::starving) {
            Check(stage == 0 && city.population == 2 && growth.GetFood() == 24 * food_unit - 1,
                  "starvation refill precedes the first notification");
            stage = 1;
        } else if (type == Notice::housing) {
            Check(stage == 2, "housing callback follows housing query");
            stage = 3;
        } else {
            Check(stage == 4 && type == Notice::low_amenities, "amenities follow housing callback");
            stage = 5;
        }
    };
    turn.housing = [&] { Check(stage == 1, "housing query order"); stage = 2; return 3; };
    turn.amenities = [&] { Check(stage == 3, "amenity query order"); stage = 4; return 0; };
    GameCore::City::Growth::DoCityGrowth(city, {6 * food_unit - 1, 9, 9}, standard, nullptr, turn);
    Check(stage == 5, "post-growth queries override the initial supplies");

    city = {1, 0};
    turn = {.turn = 50};
    turn.notify = [](WorkerCityID, Notice) { throw std::runtime_error("delivery failed"); };
    CheckThrows<std::runtime_error>([&] {
        GameCore::City::Growth::DoCityGrowth(city, {512, 1, 0}, standard, nullptr, turn);
    }, "delivery exception propagates");
    Check(growth.last_food_focus == 50 && growth.last_housing == INT32_MIN &&
          growth.last_low_amenities == INT32_MIN, "interrupted dispatch preserves earlier writes");
    growth.last_starving = INT32_MAX - 1;
    turn = {.turn = 51};
    GameCore::City::Growth::DoCityGrowth(city, {513, 3, 1, 25600, INT32_MAX - 256}, standard, nullptr, turn);
    Check(growth.last_starving == INT32_MAX - 1, "positive change skips starvation");
    city = {1, 0};
    growth.last_starving = INT32_MAX - 1;
    GameCore::City::Growth::DoCityGrowth(city, {1024, 3, 1, 25600, INT32_MAX - 256}, standard, nullptr, turn);
    Check(growth.last_starving == 51 && growth.GetFood() == 0,
          "wrapped Q8 product is negative and wrapped cooldown expiry is due");
}

void CheckPopulationChanges() {
    Simulation::City city{1, 3839};
    GameCore::City::Growth::AddGrowth(city, 768, standard);
    Check(city.population == 2 && city.growth.GetFood() == 767, "growth preserves fractional carryover");
    GameCore::City::Growth::AddGrowth(city, 768, standard);
    Check(city.population == 2 && city.growth.GetFood() == 1535, "growth accumulates food below threshold");

    city = Simulation::City{1, 0};
    GameCore::City::Growth::AddGrowth(city, (15 + 24) * food_unit, standard);
    Check(city.population == 2 && city.growth.GetFood() == 24 * food_unit,
        "carryover may equal the new threshold");
    GameCore::City::Growth::AddGrowth(city, 0, standard);
    Check(city.population == 3 && city.growth.GetFood() == 0, "an exact threshold is enough to grow");

    city = Simulation::City{1, 0};
    GameCore::City::Growth::AddGrowth(city, (15 + 24) * food_unit + 1, standard);
    Check(city.population == 2 && city.growth.GetFood() == 23 * food_unit,
        "excess carryover becomes one whole food short of the new threshold");

    city = Simulation::City{2, food_unit};
    GameCore::City::Growth::AddGrowth(city, -2 * food_unit, standard);
    Check(city.population == 1 && city.growth.GetFood() == 13 * food_unit,
        "starvation applies the original delta to the smaller city's threshold");
    GameCore::City::Growth::AddGrowth(city, -14 * food_unit, standard);
    Check(city.population == 1 && city.growth.GetFood() == 0, "starvation at population one clears food");

    city = Simulation::City{5, 1};
    GameCore::City::Growth::AddGrowth(city, -100 * food_unit, standard);
    Check(city.population == 4 && city.growth.GetFood() == 0, "starvation removes at most one citizen");
}

void CheckGrowthRollback() {
    Simulation::City city{2, 1};
    CheckThrows<std::invalid_argument>([&] { GameCore::City::Growth::AddGrowth(city, 0, Simulation::Economic{75}); },
        "unsupported game speed");
    Check(city.population == 2 && city.growth.GetFood() == 1, "invalid speed preserves the city");

    GameCore::City::Growth::AddGrowth(city, INT32_MAX, standard);
    Check(city.population == 1 && city.growth.GetFood() == 0,
          "wrapped negative store starves and the wrapped refill clamps at zero");
    city = Simulation::City{1000, 1};
    const auto threshold_q8 = standard.GetGrowthThreshold(city.population) * food_unit;
    GameCore::City::Growth::AddGrowth(city, threshold_q8, standard);
    Check(city.population == 1001 && city.growth.GetFood() == 1, "growth beyond 1000 citizens");
    city = {0, 7 * food_unit};
    GameCore::City::Growth::AddGrowth(city, 0, standard);
    Check(city.population == 1 && city.growth.GetFood() == 0, "zero population threshold");
}

void CheckCityCopies() {
    const Simulation::City original{1, 15 * food_unit - 1};
    auto copy = original;
    GameCore::City::Growth::AddGrowth(copy, 1, standard);
    Check(copy.population == 2 && copy.growth.GetFood() == 0, "growth updates the city copy");
    Check(original.population == 1 && original.growth.GetFood() == 15 * food_unit - 1,
        "growth on a copy preserves the original city");
    Check(GameCore::City::Growth::GetFoodSurplus(copy, 3 * food_unit, standard) == -food_unit,
        "copied growth reads the copied city's new population");
    Check(GameCore::City::Growth::GetFoodSurplus(original, 3 * food_unit, standard) == food_unit,
        "original growth reads the original city's population");
}

void CheckCommand() {
    std::istringstream input("1 3839 100 +768\n");
    std::ostringstream output;
    Simulation::growth_command(input, output);
    Check(output.str() == "2 767\n", "growth command result");
    std::istringstream overflow("1 2147483647 100 1");
    CheckThrows<std::overflow_error>([&] { Simulation::growth_command(overflow, output); },
        "standalone driver rejects overflowing stored food");

    for (const auto* text : {
        "0 0 100 1", "2 -1 100 1", "2 0 75 1", "1 0 100", "1 0 100 1 trailing",
        "1 0 100 1\ntrailing", "1+0 100 1", "1 0\n100 1", "1 0 100 2147483648",
    }) {
        std::istringstream invalid(text);
        std::ostringstream result;
        CheckThrows<std::invalid_argument>([&] { Simulation::growth_command(invalid, result); },
            "growth command rejects malformed or invalid input");
        Check(result.str().empty(), "invalid command writes no result");
    }
}

}  // namespace

int main() {
    try {
        CheckGrowthConstruction();
        CheckGrowthDestruction();
        CheckGrowthAssignment();
        CheckGrowthEditCity();
        CheckPopulationBroadcast();
        CheckThresholds();
        CheckGameSpeedAdjustment();
        CheckFoodConsumption();
        CheckFood();
        CheckFoodSurplus();
        CheckPlotWorkers();
        CheckWorkerScores();
        CheckWorkerCapacity();
        CheckWorkerReports();
        CheckWorkerAssignment();
        CheckWorkerReset();
        CheckPopulationEffects();
        CheckBuildingFood();
        CheckFoodYield();
        CheckContributionChanges();
        CheckHousingSources();
        CheckEntertainment();
        CheckAmenitySources();
        CheckGrowthBuildingDefinition();
        CheckProjectDefinition();
        CheckGrowthPlots();
        CheckLiveAmenities();
        CheckArchivedGrowthSources();
        CheckHousingSurplusReduction();
        CheckAmenities();
        CheckGrowthRates();
        CheckGrowthModifiers();
        CheckGrowthForecasts();
        CheckCityGrowth();
        CheckGrowthNotifications();
        CheckPopulationChanges();
        CheckGrowthRollback();
        CheckCityCopies();
        CheckCommand();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}

// XP2 test 0x288c220 Growth::RestoreVisualState
// XP2 test 0x288c230 Growth::toString
