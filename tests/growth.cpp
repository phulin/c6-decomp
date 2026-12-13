#include "c6/growth.hpp"

#include "c6/found_city.hpp"
#include "c6/initialization.hpp"
#include "c6/luxury.hpp"
#include "c6/plot_yield.hpp"
#include "c6/player_events.hpp"
#include "c6/production.hpp"
#include "c6/treasury.hpp"
#include "construction_fixture.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

constexpr std::int32_t food_unit = 256;
constexpr c6::Economic standard{100};
constexpr c6::Economic online{50};
constexpr c6::Economic quick{67};
constexpr c6::Economic epic{150};
constexpr c6::Economic marathon{300};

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

void CheckGrowthConstruction() {
    using namespace c6;
    CityGrowth g;
    Check(!g.parent && g.feature_appeal.empty() && !g.extra_appeal && !g.universal_fresh_water &&
          g.sources.housing == HousingModifiers{} && g.sources.amenities == AmenityModifiers{} &&
          !g.food_q8 && !g.other_growth_q8, "empty growth state before parent initialization");
    Check(g.last_starving == INT32_MIN && g.last_food_focus == INT32_MIN &&
          g.last_housing == INT32_MIN && g.last_low_amenities == INT32_MIN,
          "four independent clocks start at the signed minimum");
    CheckThrows<std::logic_error>([&] { (void)g.GetCity(); }, "uninitialized growth has no city");
    test::ConstructionFixture f;
    f.gameplay.Initialize(12345);
    found_city::Record city{{0, 65537}, f.grants.State(0).religion,
                            found_city::CityConstruction{&f.cities}};
    Check(&city.GetGrowth().GetCity() == &city && &city.growth == &city.GetGrowth().sources &&
          city.growth.housing == HousingModifiers{} && city.growth.amenities == AmenityModifiers{} &&
          city.GetGrowth().GetFood() == 0 && !f.gameplay.calls && f.gameplay.seed == 12345,
          "live city binds its own freshly initialized growth without gameplay draws");
}

void CheckGrowthDestruction() {
    using namespace c6;
    test::ConstructionFixture f;
    f.gameplay.Initialize(987);
    f.city.city.population = 4;
    f.city.EditGrowth().feature_appeal = {{2, 5}};
    CityGrowth g;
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
    using namespace c6;
    test::ConstructionFixture f;
    f.gameplay.Initialize(377);
    found_city::Record target{{1, 17}, f.grants.State(1).religion};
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
    const CityGrowth& alias = to;
    Check(&(to = alias) == &to && to.GetFeatureAppealModifier(1) == -5,
          "self assignment retains an independent appeal vector");
    CityGrowth copy(to);
    Check(copy.parent == &f.city && copy.feature_appeal.size() == 2 &&
          !copy.sources.amenities.queue && copy.sources.food.plot_food.empty(),
          "local value copies carry no transient queries");
    // Moving a value also uses copy assignment, so local views stay put.
    to = std::move(copy);
    Check(&to.GetCity() == &f.city && &target.growth == &to.sources &&
          target.growth.amenities.queue == &target.queue && to.GetFeatureAppealModifier(2) == 7,
          "rvalue assignment preserves query bindings");
    // FAutoVariable<Growth>::reset assigns a newly constructed value.
    to = CityGrowth{};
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
    using namespace c6;
    test::ConstructionFixture f;
    f.gameplay.Initialize(1313);
    City detached{12, 3839};
    auto& g = detached.growth;
    CheckThrows<std::logic_error>([&] { (void)g.EditCity(); }, "edit needs a parent");
    g.Initialize(f.city);
    Check(&g.EditCity() == &f.city, "edit returns the live record");
    g.EditCity().city.population = 1;
    CityGrowth::AddGrowth(detached, 768, standard);
    Check(f.city.city.GetPopulation() == 2 && detached.GetPopulation() == 12 &&
          g.GetFood() == 767 && f.city.GetGrowth().GetFood() == 0,
          "threshold and population change use the bound city while growth keeps the carry");
    CityGrowth::AddGrowth(detached, -768, standard);
    Check(f.city.city.GetPopulation() == 1 && g.GetFood() == 3072,
          "starvation edits the parent before the reduced threshold refill");
    CityGrowth::AddGrowth(detached, -3073, standard);
    Check(f.city.city.GetPopulation() == 1 && g.GetFood() == 0 &&
          f.gameplay.seed == 1313 && !f.gameplay.calls, "one citizen survives without an RNG draw");
}

void CheckPopulationBroadcast() {
    using namespace c6;
    test::ConstructionFixture f;
    f.gameplay.Initialize(311);
    f.map_rng.Initialize(534);
    auto& record = f.city;
    auto& city = record.city;
    record.districts.Initialize(record, f.cities);
    std::string sequence;
    auto off = f.game.GetSignals().city_population_changed.Subscribe(
        [&](const found_city::Record* source, int delta) {
            Check(source == &record && delta == 1, "population signal identity and delta");
            sequence += 'S';
        });
    NotificationTarget reported;
    int count = -1;
    record.population_report = [&](auto type, auto key, int population) {
        Check(type == 0x10419f1f, "population event hash");
        reported = key;
        count = population;
        sequence += 'R';
    };
    CityGrowth g;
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
    effects.workers.food_surplus_q8 = [&] { sequence += 'W'; return 0; };
    effects.religion = [&](City&, int) { sequence += 'F'; };
    effects.signal = [&](const City&, int) {
        sequence += 's';
        Check(city.population == 2 && city.growth.GetFood() == 767, "signal sees post-growth value");
        city.population = 3;
    };
    effects.report_population = [&](WorkerCityID key, int population) {
        Check(key == record.key && population == 3, "scoped report reads the live ID and population");
        sequence += 'r';
    };
    CityGrowth::AddGrowth(city, 768, standard, &effects);
    Check(sequence == "WFSsRr" && count == 3 && reported == record.GetComponentID(),
          "workers and religion precede both signals and the shared report payload");
    sequence.clear();
    city.ChangePopulation(1);
    Check(sequence == "SR" && count == 4, "live city reports with no scoped observers");
    off();
    sequence.clear();
    found_city::Record other{{2, 0x88880042}, f.grants.State(2).religion};
    other.city.population = 9;
    other.population_report = record.population_report;
    g.Initialize(other);
    g.BroadcastPopulationChange();
    Check(sequence == "R" && count == 9 && reported == NotificationTarget{2, 2, 0x88880042},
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
    CheckThrows<std::invalid_argument>([] { (void)c6::Economic{75}.AdjustForGameSpeed(1); },
        "unsupported game speed");
}

void CheckFoodConsumption() {
    Check(standard.GetFoodConsumption(7) == 14, "food consumption is two per citizen");
    Check(standard.GetFoodConsumption(1001) == 2002 && standard.GetFoodConsumption(0) == 0 &&
          standard.GetFoodConsumption(-1) == -2 && standard.GetFoodConsumption(INT32_MAX) == -2,
          "stock consumption retains signed low word");
}

void CheckFood() {
    const c6::City city{7, 1023};
    Check(city.growth.GetFood() == 1023, "food preserves raw Q8");
}

void CheckFoodSurplus() {
    const c6::City city{7, 1023};
    Check(c6::CityGrowth::GetFoodSurplus(city, 13 * food_unit + 1, standard) == -food_unit + 1,
        "negative food surplus preserves fractions");
    Check(c6::CityGrowth::GetFoodSurplus(city, 14 * food_unit + 1, standard) == 1,
        "positive food surplus preserves fractions");
    constexpr auto minimum_yield = std::numeric_limits<std::int32_t>::min();
    Check(c6::CityGrowth::GetFoodSurplus(city, minimum_yield, standard) == INT32_MAX - 3583,
          "food subtraction wraps below the signed minimum");
    Check(c6::CityGrowth::GetFoodSurplus({1 << 23, 0}, 7, standard) == 7 &&
          c6::CityGrowth::GetFoodSurplus({INT32_MAX, 0}, 1, standard) == 513,
          "consumption shifts to Q8 before subtraction");
}

void CheckPlotWorkers() {
    c6::CityCitizens citizens{{{}, {0, 1}, {1, -1}}, 2, 0};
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
    Check(c6::City::GetFoodFromTiles({yields}, citizens) == 8 * food_unit,
        "positive combined count multiplies whole plot yield");
    citizens.AssignCitizenToWorkPlot(1, 0, false);
    Check(citizens.GetPlotIndexWorkers(1) == 3 && citizens.assigned == 2 &&
            citizens.unassigned == 1, "unchecked placement bypasses capacity and pool");
}

void CheckWorkerScores() {
    using c6::SimpleScoring;
    const c6::WorkerYield yields[] = {{2, true}, {0, true, true}, {1}, {3, true}};
    const int values[] = {4, 3, 7, -1};
    std::vector<int> queries;
    c6::WorkerInputs inputs{.yields = yields};
    inputs.get_yield = [&](int index, int yield, int player) {
        Check(index == 5 && player == -1, "scoring uses no player");
        queries.push_back(yield);
        return values[yield];
    };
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
    Check(queries == std::vector<int>({2, 0, 1, 3}) && score.plot == 5 && score.food == 4
        && score.favored == 5 && score.other == 6,
        "definition order, disfavored food and single-weight gold");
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
    Check(!c6::SelectWorkerCandidates({}, 1, 2) && !c6::SelectWorkerCandidates(choices, 0, 2)
        && choices[0].plot == 2, "empty range and zero workers");
    Check(c6::SelectWorkerCandidates(choices, 1, 2) == 1 && choices[0].plot == 1,
        "worker assignment forwards the food deficit to the solver");
    SimpleScoring candidates[] = {candidate(1, 0, 0, 5), candidate(2, 0, 0, 5),
        candidate(3, 0, 1, 0), candidate(4, 0, 0, 0)};
    Check(c6::SelectWorkers(candidates, 0, 0) == 0 && candidates[0].plot == 1,
        "no available citizens leaves candidates untouched");
    Check(c6::SelectWorkers(candidates, 2, 0) == 2 && candidates[0].plot == 3
        && candidates[1].plot == 1 && candidates[2].plot == 3 && candidates[3].plot == 4,
        "knapsack keeps first tie and overwrites only the prefix in reverse row order");
    SimpleScoring deficit[] = {better, enough};
    Check(c6::SelectWorkers(deficit, 1, 2) == 1 && deficit[0].plot == 1,
        "food target changes the selected prefix");
    SimpleScoring sparse[] = {candidate(1, 0, 0, 0), candidate(2, 1, 0, 1)};
    Check(c6::SelectWorkers(sparse, 4, 0) == 1 && sparse[0].plot == 2,
        "unfilled slots and zero scores are allowed");
}

void CheckWorkerCapacity() {
    using c6::CityCitizens;
    c6::WorkerPlot plots[] = {{}, {.location = {1, 0}}};
    const c6::WorkerYield yields[] = {{2}, {0}, {1}};
    c6::WorkerInputs inputs{.city = {7, 19}, .plots = plots, .yields = yields};
    std::vector<int> queries;
    inputs.get_yield = [&](int index, int yield, int owner) {
        Check(index == 1 && owner == 7, "capacity queries the city owner's yield");
        queries.push_back(yield);
        return yield == 1 ? 1 : -1;
    };
    auto capacity = [&] { return CityCitizens::GetPlotWorkerCapacity(1, inputs); };
    auto& plot = plots[1];
    Check(!CityCitizens::CanWork(-1, inputs) && !CityCitizens::CanWork(0, inputs)
        && CityCitizens::GetPlotWorkerCapacity(2, inputs) == 0, "missing plot and city center");
    plot.present = false;
    Check(!CityCitizens::CanWork(1, inputs) && capacity() == 0, "null plot");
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
    Check(capacity() == 0 && queries.empty(), "fallout denied before any yields");
    plot.allowed_to_work_fallout = true;
    Check(capacity() == 1 && queries == std::vector<int>({0, 1}),
        "capacity stops on first positive yield in numeric order");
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
    const c6::WorkerBuilding buildings[] = {{2}, {4, true}, {}, {-1}};
    plot.buildings = buildings;
    Check(capacity() == 2, "district plus signed intact building slots");
    plot.district_slots.reset();
    Check(capacity() == 1, "missing district slots still allow building slots");
    plot.district_slots = -2;
    Check(capacity() == -1 && CityCitizens::CanWork(1, inputs), "CanWork checks nonzero capacity");
    inputs.get_yield = [](int, int, int) { return 0; };
    Check(capacity() == 0, "no positive yield excludes even a district");
}

void CheckWorkerReports() {
    c6::WorkerPlot plots[] = {{}, {.location = {3, 7}, .improvement = 4, .improvement_owner = 1}};
    c6::WorkerInputs inputs{.city = {1, 13}, .plots = plots};
    c6::CityCitizens citizens{{{}, {}}, 2};
    std::vector<int> events;
    inputs.report_workers = [&](c6::WorkerCityID id, c6::PlotCoord where, int count, int extra) {
        Check(id == inputs.city && where == plots[1].location && extra == 0,
            "worker event city, plot and extra payload");
        events.push_back(count);
    };
    inputs.report_improvement = [&](c6::PlotCoord where, c6::ImprovementWork kind) {
        Check(where == plots[1].location, "improvement location");
        events.push_back(kind == c6::ImprovementWork::Started ? 11 : 12);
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
    c6::WorkerPlot plots[] = {{}, {.location = {1, 0}}, {.location = {2, 0}}, {.present = false}};
    const c6::WorkerYield yields[] = {{1}, {0}};
    c6::WorkerInputs inputs{.city = {3, 4}, .plots = plots, .yields = yields};
    c6::CityCitizens citizens{{{1}, {}, {}, {}}, 1};
    const c6::OtherOwningCity other{inputs.city};
    Check(!other({3, 4}) && other({3, 5}) && other({2, 4}), "appeal predicate compares both fields");

    std::vector<int> calls;
    inputs.food_surplus_q8 = [&] { calls.push_back(90); return -1; };
    inputs.update_appeal = [&](int index, c6::OtherOwningCity predicate) {
        Check(!predicate(inputs.city), "appeal predicate bound to the city");
        calls.push_back(index);
    };
    inputs.get_yield = [&](int index, int yield, int player) {
        calls.push_back((player == -1 ? 20 : 10) + index);
        return index == 1 ? (yield == 1 ? 4 : 0) : (yield == 0 ? 1 : 0);
    };
    inputs.report_workers = [&](auto, c6::PlotCoord where, int count, int) {
        calls.push_back(30 + where.x * 2 + count);
    };
    Check(citizens.TryAssignAllWorkers(true, inputs) && citizens.plots[2].ordinary == 1
        && citizens.assigned == 1 && citizens.unassigned == 0,
        "negative fractional surplus rounds down and selects a one-food plot");
    Check(calls == std::vector<int>({90, 0, 1, 11, 11, 21, 21, 11, 11,
        2, 12, 22, 22, 12, 3, 12, 35}), "appeal, distinct capacity queries, scoring and reporting");
    calls.clear();
    citizens.ChangeNumCitizens({1, 0}, 0, inputs);
    Check(!calls.empty() && calls.front() == 90 && calls.back() == 3 && citizens.assigned == 1,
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
        && citizens.plots[2].ordinary == 2 && citizens.unassigned == 1 && calls.back() == 12,
        "forced count is subtracted twice, duplicate slots assigned with reports disabled");
    Check(citizens.GetPlotForcedWorkers(-1) == 0 && citizens.GetPlotForcedWorkers(4) == 0
        && citizens.GetPlotForcedWorkers(1) == 1, "forced count is bounded by city indices");

    citizens = {{{1}, {}, {}, {}}, 1};
    plots[2].present = false;
    int owner_queries = 0;
    inputs.get_yield = [&](int, int, int player) {
        return player == -1 || ++owner_queries <= 2 ? 1 : 0;
    };
    Check(citizens.TryAssignAllWorkers(true, inputs) && owner_queries == 4
        && citizens.assigned == 0 && citizens.unassigned == 1,
        "assignment rechecks capacity and skips a plot that lost its yield");
    plots[1].present = false;
    Check(citizens.TryAssignAllWorkers(true, inputs) && citizens.unassigned == 1,
        "empty candidate list still returns true");
}

void CheckWorkerReset() {
    const c6::City city{2, 0};
    c6::WorkerPlot plots[] = {{}, {.location = {1, 0}}, {.location = {2, 0}}, {.location = {3, 0}}};
    const c6::WorkerYield yields[] = {{0}};
    c6::WorkerInputs inputs{.plots = plots, .yields = yields};
    inputs.get_yield = [](int plot, int, int) { return plot; };
    inputs.food_surplus_q8 = [] { return 0; };
    std::vector<int> reports;
    inputs.report_workers = [&](auto, c6::PlotCoord where, int count, int) {
        reports.push_back(where.x * 10 + count);
    };
    c6::CityCitizens citizens{{{}, {1, 3}, {1, 1}, {}}, -2, 2};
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
    c6::City city{1, 3839};
    c6::CityCitizens citizens{{{1}, {1}, {}}, 0, 1};
    const c6::WorkerPlot plots[] = {{}, {.location = {1, 0}}, {.location = {2, 0}}};
    const c6::WorkerYield yields[] = {{0}};
    const int food[] = {2, 2, 2};
    c6::GrowthSources sources;
    sources.food.plot_food = food;
    sources.food.other_base_q8 = food_unit;  // Granary
    c6::PopulationEffects effects{citizens, {.city = {0, 65536}, .plots = plots, .yields = yields}};
    auto& workers = effects.workers;
    std::vector<int> calls;
    workers.food_surplus_q8 = [&] {
        calls.push_back(1);
        return c6::CityGrowth::GetFoodSurplus(city, city.GetFoodYield(sources, citizens), standard);
    };
    workers.get_yield = [&](int index, int, int) { return food[index]; };
    workers.report_workers = [&](auto, auto, int, int) { calls.push_back(2); };
    int expected_delta = 1;
    int expected_food = 767;
    int expected_population = 2;
    effects.religion = [&](c6::City& changed, int delta) {
        Check(&changed == &city && delta == expected_delta && city.GetPopulation() == expected_population
            && city.growth.GetFood() == expected_food && citizens.assigned == expected_population,
            "religion sees new population and workers before the final food adjustment");
        calls.push_back(3);
    };
    effects.signal = [&](const c6::City& changed, int delta) {
        Check(&changed == &city && delta == expected_delta, "population signal carries delta");
        calls.push_back(4);
    };
    effects.report_population = [&](c6::WorkerCityID id, int count) {
        Check(id == workers.city && count == expected_population, "report carries absolute population");
        calls.push_back(5);
    };
    city.ChangePopulation(-1, &effects);
    city.ChangePopulation(-5, &effects);
    Check(city.GetPopulation() == 1 && calls.empty(), "reject nonpositive result before all effects");

    c6::CityGrowth::DoCityGrowth(city, {city.GetFoodYield(sources, citizens), 8, 2}, standard, &effects);
    Check(calls == std::vector<int>({1, 2, 3, 4, 5}) && city.growth.GetFood() == 767
        && city.GetFoodYield(sources, citizens) == 1792 && citizens.plots[2].ordinary == 1,
        "Granary growth reaches automatic assignment, religion, signal and report");
    calls.clear();
    c6::CityGrowth::DoCityGrowth(city, {city.GetFoodYield(sources, citizens), 8, 2}, standard, &effects);
    Check(city.growth.GetFood() == 1535 && calls.empty(), "no population callbacks below threshold");

    expected_delta = -1;
    expected_food = -1;
    expected_population = 1;
    c6::CityGrowth::AddGrowth(city, -1536, standard, &effects);
    Check(calls == std::vector<int>({1, 2, 3, 4, 5}) && city.growth.GetFood() == 2304,
        "starvation callback sees negative food before refill from full deficit");
    calls.clear();
    c6::CityGrowth::AddGrowth(city, -2305, standard, &effects);
    Check(calls.empty() && city.growth.GetFood() == 0, "population one starvation suppresses effects");

    expected_delta = 0;
    expected_food = 0;
    city.ChangePopulation(0, &effects);
    Check(calls == std::vector<int>({1, 3, 4, 5}), "zero delta still runs every population stage");
    expected_delta = 1;
    expected_food = 24 * food_unit + 1;
    expected_population = 2;
    c6::CityGrowth::AddGrowth(city, 39 * food_unit + 1, standard, &effects);
    Check(city.growth.GetFood() == 23 * food_unit, "carryover cap follows the callbacks");

    calls.clear();
    effects.signal = [&](const c6::City&, int) { city.population = 3; };
    effects.report_population = [&](auto, int count) {
        Check(count == 3, "event reads population after signal");
        calls.push_back(5);
    };
    effects.religion = {};
    city.ChangePopulation(0, &effects);
    Check(calls == std::vector<int>({1, 5}), "report reflects a subscriber write");
    city = {1, 1};
    calls.clear();
    CheckThrows<std::invalid_argument>([&] {
        c6::CityGrowth::AddGrowth(city, 15 * food_unit, c6::Economic{75}, &effects);
    }, "speed validation precedes effects");
    Check(calls.empty() && city.GetPopulation() == 1 && city.growth.GetFood() == 1,
        "rejected growth leaves subscribers untouched");

    city = {1, 0};
    citizens = {{{1}, {1}, {}}, 0, 1};
    effects.signal = [&](const c6::City&, int delta) {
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
    using c6::City;
    const std::int32_t changes[] = {2, -1};
    c6::GrowthBuilding buildings[] = {
        {.present = true, .food = {.base = 1, .powered_changes = changes,
            .per_era = 2, .era_created = 1, .adjustment = 3, .feature = -1,
            .modifier_percent = 25, .city_states = -2}},
        {.present = true, .food = {.base = -1}},
        {.present = true, .pillaged = true, .food = {.base = 7}},
        {.food = {.base = 8}},
    };
    c6::GrowthSources sources{buildings};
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
    const c6::City city{3, 513};
    const c6::CityCitizens citizens{{{1, 0}}};
    constexpr std::int32_t plot_food[] = {2};
    c6::GrowthSources sources;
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
    const auto inputs = c6::CityGrowth::ResolveInputs(city, sources, citizens, standard);
    Check(inputs.food_yield_q8 == 865 && inputs.amenities == 0 && inputs.housing == 2,
        "food includes fractional percent and skips non-food penalties");
    Check(c6::CityGrowth::GetFoodSurplus(city, inputs.food_yield_q8, standard) == -671,
        "consumption follows the yield modifier");
}

void CheckContributionChanges() {
    using c6::AmenitySources;
    using c6::HousingSources;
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

    HousingSources h;
    check_delta(h, h.water_adjustment, &HousingSources::ChangeHousingFromWaterModifier);
    check_delta(h, h.building_adjustment, &HousingSources::ChangeHousingFromBuildingsModifier);
    check_delta(h, h.improvement_adjustment, &HousingSources::ChangeHousingFromImprovementsModifier);
    check_delta(h, h.district_adjustment, &HousingSources::ChangeHousingFromDistrictsModifier);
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
    check_delta(a, a.districts, &AmenitySources::ChangeAmenitiesFromDistricts);
    check_delta(a, a.natural_wonders, &AmenitySources::ChangeAmenitiesFromNaturalWonders);
    check_delta(a, a.traits, &AmenitySources::ChangeAmenitiesFromTraits);
    check_delta(a, a.add_per_adjacent_luxury, &AmenitySources::ChangeAddAmenityPerAdjacentLuxury);
    check_delta(a, a.extra_per_local_luxury, &AmenitySources::ChangeExtraAmenityModifier);
    check_delta(a, a.per_qualifying_religion,
        &AmenitySources::ChangeAmenitiesFromReligionAmenitiesFollowers);
    check_delta(a, a.minimum_followers, &AmenitySources::ChangeAmenitiesFromReligionMinimumFollowers);
    a.ChangeAddAmenityPerAdjacentLuxury(-1);
    Check(!a.GetAddAmenityPerAdjacentLuxury(), "negative luxury counter is inactive");
}

void CheckHousingSources() {
    using c6::CityGrowth;
    c6::GrowthSources sources;
    auto& housing = sources.housing;
    Check(CityGrowth::GetHousingFromWater(housing) == 2, "dry land");
    housing.coastal_land = true;
    Check(CityGrowth::GetHousingFromWater(housing) == 3, "coast");
    housing.owner_fresh_water_bonus = true;
    Check(CityGrowth::GetHousingFromWater(housing) == 5, "owner bonus supersedes coast");
    housing.adjacent[0] = {true, false};
    housing.adjacent[1] = {true, true, true};
    housing.adjacent[2] = {false, true};
    Check(!CityGrowth::HasAqueduct(housing), "ignore incomplete, pillaged and unrelated districts");
    housing.adjacent[5] = {true, true};
    Check(CityGrowth::HasAqueduct(housing), "check all six directions");
    Check(CityGrowth::GetHousingFromWater(housing) == 7, "aqueduct boost on fresh water");
    housing.no_fresh_water_housing = true;
    Check(housing.GetNoFreshWaterHousing(), "positive water suppression counter");
    Check(CityGrowth::GetHousingFromWater(housing) == 6, "aqueduct minimum survives suppression");
    housing.adjacent[5].pillaged = true;
    Check(CityGrowth::GetHousingFromWater(housing) == 2, "suppression also skips the coast");
    housing.water_adjustment = -1;
    housing.adjacent[5].pillaged = false;
    Check(CityGrowth::GetHousingFromWater(housing) == 5, "water adjustment follows minimum");
    housing.has_plot = false;
    Check(CityGrowth::GetHousingFromWater(housing) == 0, "missing plot skips adjustment");

    constexpr c6::GrowthBuilding buildings[] = {
        {1, 0, true}, {-5, 0, true}, {4, 0, false}, {2, 0, true, true},
    };
    sources.buildings = buildings;
    housing.building_adjustment = -2;
    Check(CityGrowth::GetHousingFromBuildings(sources) == -1,
        "only positive intact buildings count before signed adjustment");

    c6::ImprovementHousing plots[] = {
        {2, 1, true}, {1, 2, true}, {5, 3, false}, {4, 3, true, true}, {0, 1, true},
    };
    housing.improvements = plots;
    housing.improvement_adjustment = 1;
    Check(CityGrowth::GetHousingFromImprovements(housing) == 2,
        "last qualifying divisor truncates the combined sum before adjustment");
    plots[1].tiles_required = 0;
    Check(CityGrowth::GetHousingFromImprovements(housing) == 4, "divisor below two skips division");

    constexpr c6::AppealHousingChange changes[] = {{4, 2}, {2, 1}, {-1, 0}, {-3, -1}, {-100, -2}};
    const c6::DistrictHousing districts[] = {
        {4, true, false, 4, changes}, {4, true, false, -2, changes},
        {0, true, false, 5, changes}, {5, false, false}, {3, true, true}, {-1, true, false},
    };
    Check(CityGrowth::AdjustHousingForAppeal(districts[0]) == 6, "first inclusive appeal threshold");
    Check(CityGrowth::AdjustHousingForAppeal(districts[1]) == 3, "negative appeal");
    Check(CityGrowth::AdjustHousingForAppeal(districts[5]) == -1, "no appeal rows");
    housing.districts = districts;
    housing.housing_per_district = 2;
    housing.district_count = 3;
    housing.district_adjustment = -1;
    Check(CityGrowth::GetHousingFromDistricts(housing) == 13,
        "per-district bonus plus complete intact districts with nonzero housing");
    housing.civics = 1;
    Check(housing.GetHousingFromCivics() == 1, "civics housing");
    housing.great_people = 2;
    Check(housing.GetHousingFromGreatPeople() == 2, "great people housing");
    housing.starting_era = 3;
    Check(housing.GetHousingFromStartingEra() == 3, "starting era housing");
    housing.great_works = 4;
    Check(housing.GetHousingFromGreatWorks() == 4, "great works housing");
    Check(CityGrowth::GetHousing(sources) == 26, "sum signed housing components before clamp");
    housing.great_works = -30;
    Check(CityGrowth::GetHousing(sources) == 0, "negative total housing clamps to zero");
    housing.great_works = std::numeric_limits<std::int32_t>::max();
    Check(CityGrowth::GetHousing(sources) == 0, "housing wraps to signed 32 bits before clamp");
}

void CheckEntertainment() {
    using namespace c6;
    RegionalBuilding copies[] = {
        {1, 0, 8, true, false, false},  // Absent.
        {7, 1, 7, true, false, true, false}, // No source district to extend the range.
        {6, 0, 9, true, false, true, false},
        {4, 0, INT32_MAX}, // Wrapped negative value.
        {1, INT32_MAX, 15}, // Wrapped negative range.
    };
    GrowthBuilding buildings[] = {
        {.entertainment = 1, .power_bonus = 2, .regional_range = 6, .regional_copies = copies},
        {.entertainment = -2, .present = true, .power_bonus = 1},
    };
    const DistrictEntertainment districts[] = {{-5, -1, true, false}};
    Check(buildings[0].GetEntertainmentBonusWithPower() == 2 &&
          copies[1].GetExtraRegionalRange() == 1 && copies[1].GetExtraRegionalEntertainment() == 7 &&
          districts[0].GetExtraEntertainment() == -1, "regional and local entertainment getters");
    GrowthSources sources{buildings};
    sources.amenities.district_entertainment = districts;
    const auto total = [&] { return CityGrowth::GetAmenitiesFromEntertainment(sources); };
    Check(total() == 0, "source power applies even without a district, local negative base survives");
    copies[2].pillaged = true;
    sources.amenities.fully_powered = true;
    Check(total() == -2, "regional maximum starts at zero and district extra stays signed");

    CityBuildQueue queue;
    const ProjectAmenities projects[] = {{}, {0}, {5}};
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
    using c6::CityGrowth;
    c6::GrowthSources sources;
    auto& amenities = sources.amenities;
    constexpr std::int32_t luxuries[] = {2, 0, 1};
    amenities.assigned_luxuries = 1;
    amenities.local_luxury_counts = luxuries;
    amenities.extra_per_local_luxury = 2;
    Check(amenities.GetExtraAmenityModifier() == 2, "bonus per local luxury type");
    amenities.adjacent_luxury_plots = 3;
    Check(CityGrowth::GetAmenitiesFromLuxuries(amenities) == 5, "local bonus once per luxury type");
    amenities.add_per_adjacent_luxury = true;
    Check(amenities.GetAddAmenityPerAdjacentLuxury(), "positive adjacent luxury counter");
    Check(CityGrowth::GetAmenitiesFromLuxuries(amenities) == 8, "adjacency bonus counts plots");
    amenities.extra_per_local_luxury = -1;
    Check(CityGrowth::GetAmenitiesFromLuxuries(amenities) == 4, "negative local bonus skipped");

    constexpr std::int32_t followers[] = {1, 2, 6};
    amenities.followers = followers;
    amenities.religion = -1;
    amenities.per_qualifying_religion = 2;
    Check(amenities.GetAmenitiesFromReligionAmenitiesFollowers() == 2, "bonus for each qualifying religion");
    amenities.minimum_followers = 2;
    Check(amenities.GetAmenitiesFromReligionMinimumFollowers() == 2, "religion follower threshold");
    Check(CityGrowth::GetAmenitiesFromReligion(amenities) == 3, "bonus per qualifying religion");
    amenities.minimum_followers = 0;
    Check(CityGrowth::GetAmenitiesFromReligion(amenities) == -1, "zero threshold disables bonus");

    constexpr c6::RegionalBuilding copies[] = {
        {5}, {7, 1, 2, true}, {8, 1, 10, true}, {4, 0, 10, true, true},
    };
    const c6::GrowthBuilding buildings[] = {
        {0, 2, true, false, 1}, {0, 5, true, true}, {0, 6, false}, {0, -1, true},
        {0, 1, false, false, 2, 6, copies}, {0, 1, true, false, 0, 6, copies},
    };
    sources.buildings = buildings;
    Check(CityGrowth::GetAmenitiesFromEntertainment(sources) == 10,
        "local two plus best in-range copy per type (five and three), using source power");
    constexpr c6::DistrictEntertainment districts[] = {
        {1, 1, true, false}, {-1, 1, true, false}, {5, 1, false, false}, {5, 1, true, true},
    };
    amenities.fully_powered = true;
    amenities.district_entertainment = districts;
    c6::CityBuildQueue queue;
    queue.entries.push_back({{c6::ProductionKind::project, 0}});
    const c6::ProjectAmenities projects[] = {{-2}};
    amenities.queue = &queue;
    amenities.projects = projects;
    Check(CityGrowth::GetAmenitiesFromEntertainment(sources) == 12,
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
    Check(CityGrowth::GetAmenities(sources, standard) == 76, "net amenities before citizen demand");
    amenities.war_weariness = 80;
    Check(CityGrowth::GetAmenities(sources, standard) == -1, "losses can make amenities negative");
    constexpr c6::Economic disabled{100, false};
    Check(!disabled.AmenitiesEnabled() && CityGrowth::GetAmenities(sources, disabled) == 0 &&
            disabled.GetAmenitiesNeeded(5) == 0, "capability disables supply and demand");
    Check(CityGrowth::GetHappiness({5, 0}, -8, disabled) == c6::Happiness::Content,
        "disabled amenities ignore resolved supply as well as demand");
}

void CheckGrowthPlots() {
    using namespace c6;
    constexpr std::uint32_t luxury = 0xa9f06a65;
    const Map map{10, 8, true, false};
    plot_yield::Definitions defs{};
    defs.resources = {{123, luxury, "luxury"}, {111, luxury, "luxury"}, {222, 42, "bonus"}};
    defs.conditions = {plot_yield::Condition{111, true}};
    plot_yield::Rules rules{map, defs};
    plot_yield::Player owner;
    owner.unlocked = {true, false, true};
    rules.players.slots[0] = {0, &owner};
    const religion::PlayerReligion player{0};
    found_city::Record record{{0, 65537}, player};
    record.identity.location = {0, 4};
    rules.cities = {{record.key}, {{1, 65537}}, {{0, 65538}}};
    std::vector<found_city::Plot> plots(map.GetPlotCount());
    constexpr ImprovementHousingRule improvements[]{{3, 1}, {1, 2}, {0, 1}};
    const GrowthPlots area{record, rules, plots, improvements};
    Check(&area.GetCity() == &record, "growth refers to the original city");
    Check(improvements[1].GetHousing() == 1 && improvements[1].GetTilesRequired() == 2,
        "distinct housing and divisor fields");
    Check(area.GetResourceClassTypeHash(defs.resources[0]) == luxury &&
          area.FindResource(2) == &defs.resources[2] && area.FindResource(111) == &defs.resources[1] &&
          !area.FindResource(400), "resource index, type hash and missing definition");

    const auto plot = [&](int i) {
        return found_city::CityHexspace::GetPlotFromCityIndex(map, record, i);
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
    Check(CityGrowth::GetHousingFromImprovements(housing) == 2,
        "both owner and ID must match, last positive rule divides the combined four points");
    auto& amenities = record.growth.amenities;
    amenities.area = &area;
    amenities.ChangeAddAmenityPerAdjacentLuxury(2);
    amenities.ChangeExtraAmenityModifier(3);
    Check(CityGrowth::GetAmenitiesFromLuxuries(amenities) == 7,
        "four adjacent plots and one local luxury type, excluding the center from the ring");
    owner.unlocked[1] = true;
    Check(area.CountLocalResourceTypes(1, false) == 2 && area.CountLocalResourceTypes(1, true) == 1,
        "local count checks only working city ID and needs any intact improvement");
    Check(CityGrowth::GetAmenitiesFromLuxuries(amenities) == 10, "newly visible luxury type");
    rules.plots[plot(1)->index].pillaged = true;
    rules.plots[plot(2)->index].pillaged = true;
    Check(CityGrowth::GetHousingFromImprovements(housing) == 3 &&
          CityGrowth::GetAmenitiesFromLuxuries(amenities) == 7, "live pillage removes the last divisor and one type");
    const GrowthPlots missing{record, rules, plots};
    housing.area = &missing;
    CheckThrows<std::invalid_argument>([&] { (void)CityGrowth::GetHousingFromImprovements(housing); },
        "missing housing rule");
    rules.plots[plot(5)->index].resource = 999;
    Check(CityGrowth::GetAmenities(record.growth, Economic{100, false}) == 0,
        "disabled amenities skip invalid map inputs");
    CheckThrows<std::invalid_argument>([&] { visit(plot(5)); }, "missing adjacent resource definition");
}

void CheckLiveAmenities() {
    using namespace c6;
    constexpr std::uint32_t id = 65537;
    CityWarWeariness weariness{{{id, 4}, {1, 90}, {id, -1}}};
    Check(weariness.GetCityWarWeariness(id) == 3 && !weariness.GetCityWarWeariness(7),
        "signed duplicate rows, full city ID and no matches");
    weariness.entries.push_back({id, std::numeric_limits<std::int32_t>::max()});
    Check(weariness.GetCityWarWeariness(id) == std::numeric_limits<std::int32_t>::min() + 2,
        "city weariness wraps before subtraction");
    weariness.entries.pop_back();

    const ResourceDefinition definitions[]{{ResourceClass::Luxury, 4}};
    PlayerResources resources{definitions};
    Treasury treasury{0};
    religion::CityReligion faith;
    faith.entries = {{5, 2}, {0, 7}, {3, 1}};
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
    Check(CityGrowth::GetAmenitiesLostFromWarWeariness(amenities) == 3 &&
          CityGrowth::GetAmenitiesFromReligion(amenities) == 3 &&
          CityGrowth::GetAmenities(sources, standard) == 0,
          "live losses and followers replace isolated inputs, only listed religions count");
    resources.Stock()[0].amounts[0] = 1;
    resources.AllocateLuxuries(cities, standard);
    treasury.SetGoldBalance(-256);
    Check(treasury.ApplyBankruptcyPenalties() == 0 && treasury.GetBankruptcyAmenities() == 1,
        "bankruptcy without a disband");
    faith.entries[2].followers = 2;
    weariness.entries.clear();
    Check(CityGrowth::GetAmenitiesFromLuxuries(amenities) == 1 &&
          CityGrowth::GetAmenities(sources, standard) == 6, "allocation plus two faith bonuses less bankruptcy");
    resources.AllocateLuxuries({}, standard);
    Check(CityGrowth::GetAmenities(sources, standard) == 5, "cleared allocation takes effect immediately");
    City city{4, 0};
    sources.housing.ChangeHousingFromCivicsModifier(5);
    sources.food.other_base_q8 = 9 * 256;
    const auto inputs = CityGrowth::ResolveInputs(city, sources, {}, standard);
    Check(inputs.housing == 7 && inputs.amenities == 5 && CityGrowth::GetAmenitiesNeeded(city, standard) == 2,
        "live contributions feed growth inputs");
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.growth.GetFood() == 281, "Happy city gains Q8 surplus with no occupation adjustment");
    city.ChangePopulation(1);
    Check(CityGrowth::GetAmenitiesNeeded(city, standard) == 3 &&
          CityGrowth::GetAmenitiesNeeded(city, Economic{100, false}) == 0,
          "amenity demand uses current population and capability");
}

void CheckArchivedGrowthSources() {
    using c6::CityGrowth;
    c6::GrowthBuilding buildings[] = {{1, 2, true}, {2, 0, false}};  // Palace and Granary.
    c6::GrowthSources capital{buildings};
    capital.housing.fresh_water = true;
    Check(CityGrowth::GetHousingFromBuildings(capital) == 1 && CityGrowth::GetHousing(capital) == 6,
        "Granary fixture before completion");
    buildings[1].present = true;
    Check(CityGrowth::GetHousingFromBuildings(capital) == 3 && CityGrowth::GetHousing(capital) == 8,
        "Granary fixture after completion");
    c6::City city{2, 767};
    const c6::GrowthInputs inputs{1792, CityGrowth::GetHousing(capital),
        CityGrowth::GetAmenities(capital, standard)};
    Check(CityGrowth::GetHousingGrowthModifier(city, inputs.housing, standard) == 256,
        "Granary housing modifier");
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 2 && city.growth.GetFood() == 1535, "Granary second round");

    buildings[1].present = false;
    c6::GrowthSources second_city;
    for (const auto assigned : {1, 2}) {
        capital.amenities.assigned_luxuries = assigned;
        second_city.amenities.assigned_luxuries = assigned;
        Check(CityGrowth::GetAmenitiesFromLuxuries(capital.amenities) == assigned &&
                CityGrowth::GetAmenities(capital, standard) == assigned + 2 &&
                CityGrowth::GetAmenities(second_city, standard) == assigned,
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
    using c6::Happiness;
    Check(standard.GetAmenitiesNeeded(1) == 1, "first citizen needs an amenity");
    Check(standard.GetAmenitiesNeeded(2) == 1, "second citizen shares an amenity");
    Check(standard.GetAmenitiesNeeded(3) == 2, "odd population rounds up");
    Check(standard.GetAmenitiesNeeded(0) == 0 && standard.GetAmenitiesNeeded(-12) == 0 &&
          standard.GetAmenitiesNeeded(1001) == 501 && standard.GetAmenitiesNeeded(INT32_MAX - 1) == 1073741823 &&
          standard.GetAmenitiesNeeded(INT32_MAX) == 0 && c6::Economic{100, false}.GetAmenitiesNeeded(1001) == 0,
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
    const c6::City city{5, 0};
    Check(c6::CityGrowth::GetHappiness(city, -2, standard) == Happiness::Unrest,
        "net amenities can be negative");
    Check(c6::CityGrowth::GetHappinessGrowthModifier(city, 6, standard) == 2560,
        "surplus of three amenities is Happy");
}

void CheckGrowthRates() {
    using c6::CityGrowth;
    c6::initialization::Configuration config;
    constexpr std::uint32_t ancient = 0x18008, modern = 0x4000;
    config.eras = {{ancient, 0}, {modern, 5}, {0x10000, 6}};
    config.start_eras = {{modern, 1500}, {ancient, -4000}};
    const int values[] = {0, -10};
    c6::GrowthRates rates{config, values};
    Check(rates.FindStartEra(0) == values && rates.FindStartEra(ancient) == values + 1 &&
          !rates.FindStartEra(2), "start era index, hash and absent row");
    config.start_era = 0;
    Check(rates.GetGrowthRate() == 0, "zero growth rate is valid");
    config.start_era = modern;
    Check(rates.GetGrowthRate() == -10, "resolved era position takes precedence over the start era hash");
    c6::GrowthInputs inputs{0, 3, 1, 25600, 2, 75, &rates};
    Check(CityGrowth::GetOtherGrowthModifier(inputs) == -24, "live negative rate overrides supplied percent");
    config.start_era = 2;
    Check(rates.GetGrowthRate() == 1 && CityGrowth::GetOtherGrowthModifier(inputs) == 4,
          "absent start era defaults to one percent");
    config.start_era = 0x9876;
    Check(rates.GetGrowthRate() == 1, "unresolved configured era");
    config.start_era = 1;
    CheckThrows<std::invalid_argument>([&] { (void)c6::GrowthRates{config, {}}.GetGrowthRate(); },
        "present row requires its growth column");

    c6::City city{1, 0};
    city.growth.ChangeOtherGrowthModifier(-10);
    Check(city.growth.other_growth_q8 == -10 &&
          CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 222,
          "stored and external city adjustments compose with live era growth");
    city.growth.ChangeOtherGrowthModifier(INT32_MIN);
    Check(city.growth.other_growth_q8 == INT32_MAX - 9, "stored growth adjustment wraps");
    inputs = {0, 3, 1, 25600, INT32_MAX, 1};
    Check(CityGrowth::GetOtherGrowthModifier(inputs) == INT32_MIN + 1, "era and adjustment wrap");
    inputs.start_era_growth_percent = 0;
    Check(CityGrowth::GetOverallGrowthModifier({1, 0}, inputs, standard) == 0,
          "negative wrapped additive modifier clamps before housing");
    inputs = {0, 3, 1, 25600, 0, 838860800};
    Check(CityGrowth::GetOtherGrowthModifier(inputs) == INT32_MIN, "whole float rate shifts to signed Q8");
}

void CheckGrowthModifiers() {
    Check(c6::CityGrowth::GetOccupationGrowthModifier() == 0 &&
          c6::CityGrowth::GetOccupationGrowthModifier(1.5f) == 384 &&
          c6::CityGrowth::GetOccupationGrowthModifier(-0.1f) == -26 &&
          c6::CityGrowth::GetOccupationGrowthModifier(-0x1p-30f) == -256,
          "occupation parameter is a Q8 fraction with a masked low byte");
    using c6::CityGrowth;
    const c6::City city{2, 0};
    Check(CityGrowth::GetHousingGrowthModifier(city, -5, standard) == 64,
        "housing is clamped to zero before subtracting population");
    Check(CityGrowth::GetHousingGrowthModifier(city, 3, standard) == 128,
        "housing uses the current population");
    Check(CityGrowth::GetLoyaltyLevel(-1) == -1 && CityGrowth::GetLoyaltyLevel(0) == 0
        && CityGrowth::GetLoyaltyLevel(26 * 256 - 1) == 0 && CityGrowth::GetLoyaltyLevel(26 * 256) == 1
        && CityGrowth::GetLoyaltyLevel(51 * 256) == 2 && CityGrowth::GetLoyaltyLevel(76 * 256) == 3
        && CityGrowth::GetLoyaltyLevel(101 * 256 - 1) == 3 && CityGrowth::GetLoyaltyLevel(101 * 256) == -1,
        "whole loyalty selects the first inclusive stock level");
    Check(CityGrowth::GetLoyaltyGrowthModifier(-1) == 256, "no loyalty level gives full growth");
    Check(CityGrowth::GetLoyaltyGrowthModifier(26 * 256 - 1) == 0, "25 fractional loyalty");
    Check(CityGrowth::GetLoyaltyGrowthModifier(26 * 256) == 64, "26 loyalty");
    Check(CityGrowth::GetLoyaltyGrowthModifier(51 * 256 - 1) == 64, "50 fractional loyalty");
    Check(CityGrowth::GetLoyaltyGrowthModifier(51 * 256) == 192, "51 loyalty");
    Check(CityGrowth::GetLoyaltyGrowthModifier(76 * 256 - 1) == 192, "75 fractional loyalty");
    Check(CityGrowth::GetLoyaltyGrowthModifier(76 * 256) == 256, "76 loyalty");

    c6::GrowthInputs inputs{0, 4, 0};
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 218,
        "minus 15 percent divides toward zero");
    inputs.amenities = -2;
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 180,
        "minus 30 percent divides toward zero");
    inputs.amenities = 6;
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 307,
        "plus 20 percent loses the fractional Q8 remainder");
    inputs.amenities = -4;
    inputs.city_modifier_q8 = 13;
    inputs.start_era_growth_percent = 10;
    Check(CityGrowth::GetOtherGrowthModifier(inputs) == 38, "city and starting era add separately");
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 38,
        "other bonuses still apply at minus 100 percent happiness");
    inputs.start_era_growth_percent = -10;
    Check(CityGrowth::GetOtherGrowthModifier(inputs) == -13, "float conversion floors a negative rate");
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 0,
        "negative total growth is clamped to zero");

    inputs = {1793, 2, 4, 75 * 256, 13};
    // A factor of 294 becomes 73 after housing, then 54 after loyalty.
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 54,
        "each multiplication discards its own low bits, housing first");
}

void CheckGrowthForecasts() {
    using c6::CityGrowth;
    const c6::City city{1, 0};
    c6::GrowthInputs inputs{4 * food_unit, 3, 1};
    Check(CityGrowth::GetTurnsUntilGrowth(city, inputs, standard) == 8, "ceil 7.5 turns");
    Check(CityGrowth::GetTurnsUntilGrowth(city, inputs, online) == 4, "forecast uses scaled threshold");
    inputs.housing = 2;
    Check(CityGrowth::GetTurnsUntilGrowth(city, inputs, standard) == 15, "forecast applies housing");
    inputs.food_yield_q8 = 2 * food_unit + 1;
    Check(CityGrowth::GetTurnsUntilGrowth(city, inputs, standard) == -1,
        "rounded zero change has no growth forecast");
    inputs.food_yield_q8 = 2 * food_unit;
    Check(CityGrowth::GetTurnsUntilGrowth(city, inputs, standard) == -1, "zero surplus");
    inputs.food_yield_q8 = 0;
    Check(CityGrowth::GetTurnsUntilGrowth(city, inputs, standard) == -1, "deficit");
    inputs = {4 * food_unit, 3, 1};
    Check(CityGrowth::GetTurnsUntilGrowth({1, 3839}, inputs, standard) == 0,
        "one Q8 tick over 512 rounds to zero before taking the ceiling");
    Check(CityGrowth::GetTurnsUntilGrowth({1, 3838}, inputs, standard) == 1,
        "two Q8 ticks over 512 retain a fractional turn");
    Check(city.population == 1 && city.growth.GetFood() == 0, "forecast preserves the city");

    Check(CityGrowth::GetTurnsUntilStarvation(city, 0, standard) == -1, "population one cannot starve");
    Check(CityGrowth::GetTurnsUntilStarvation({2, 0}, 4 * food_unit, standard) == -1,
        "no starvation without a deficit");
    Check(CityGrowth::GetTurnsUntilStarvation({2, 0}, 2 * food_unit, standard) == 1,
        "empty food store gives one turn");
    Check(CityGrowth::GetTurnsUntilStarvation({2, 513}, 2 * food_unit, standard) == 1,
        "starvation also truncates a sub-Q8 remainder");
    Check(CityGrowth::GetTurnsUntilStarvation({2, 514}, 2 * food_unit, standard) == 2,
        "starvation rounds a Q8 remainder up");

    c6::City depleted{2, 512};
    Check(CityGrowth::GetTurnsUntilStarvation(depleted, 512, standard) == 1,
        "starvation estimate counts the turn that reaches zero food");
    CityGrowth::DoCityGrowth(depleted, {512, 4, 1}, standard);
    Check(depleted.population == 2 && depleted.growth.GetFood() == 0,
        "an exact deficit empties the food store without removing a citizen");
}

void CheckCityGrowth() {
    using c6::CityGrowth;
    // Neutral modifiers and query values from the archived city production batch.
    c6::City city{1, 0};
    constexpr c6::GrowthBuilding palace[] = {{1, 2, true}};
    c6::GrowthSources sources{palace};
    sources.housing.fresh_water = true;
    c6::GrowthInputs inputs{1024, CityGrowth::GetHousing(sources),
        CityGrowth::GetAmenities(sources, standard)};
    Check(inputs.housing == 6 && inputs.amenities == 2, "city batch housing and amenities");
    Check(CityGrowth::GetFoodSurplus(city, inputs.food_yield_q8, standard) == 512,
        "city batch surplus");
    Check(CityGrowth::GetHappiness(city, inputs.amenities, standard) == c6::Happiness::Content,
        "city batch happiness");
    Check(CityGrowth::GetHappinessGrowthModifier(city, inputs.amenities, standard) == 0 &&
            CityGrowth::GetHousingGrowthModifier(city, inputs.housing, standard) == 256 &&
            CityGrowth::GetLoyaltyGrowthModifier(inputs.loyalty_q8) == 256,
        "city batch component modifiers");
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 256, "city batch factor");
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 1 && city.growth.GetFood() == 512, "city batch food and population");

    city = {2, 6100};
    inputs = {1793, 2, 4, 75 * 256, 13};
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 3 && city.growth.GetFood() == 118,
        "769 surplus scaled by 54 gives 162 before threshold and carryover");
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 50,
        "new citizen increases amenity demand for the next step");

    city = {2, 6144};
    inputs = {4 * food_unit, 0, 0, 0, std::numeric_limits<std::int32_t>::max()};
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 3 && city.growth.GetFood() == 0,
        "zero surplus skips modifier calculation but still processes an exact threshold");
    inputs.food_yield_q8 = 5 * food_unit - 1;
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 2 && city.growth.GetFood() == 5887,
        "deficit skips modifiers and applies the full fractional loss on starvation");

    inputs.food_yield_q8 = 5 * food_unit;
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 2 && city.growth.GetFood() == 5887,
        "wrapped growth modifier clamps to zero");
    inputs = {5 * food_unit, 4, 1, 0};
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 2 && city.growth.GetFood() == 5887,
        "low loyalty can prevent positive growth");

    city = {5, 7};
    inputs = {13 * food_unit, 0, 20};
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 5 && city.growth.GetFood() == 7,
        "a five-housing deficit prevents even ecstatic growth");
    inputs.food_yield_q8 = 9 * food_unit;
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 4 && city.growth.GetFood() == 43 * food_unit,
        "housing and amenities have no effect on a food deficit");
}

void CheckGrowthNotifications() {
    using namespace c6;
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
        CityGrowth::DoCityGrowth(city, inputs, standard, nullptr, turn);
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
    CityCitizens citizens;
    PopulationEffects effects{citizens, {.yields = food, .food_index = 7}};
    notices.clear();
    turn.turn = 25;
    CityGrowth::DoCityGrowth(city, {512, 3, 1}, standard, &effects, turn);
    Check(notices.empty(), "worker focus uses food type, independent of definition order");
    food[1].favored = false;
    CityGrowth::DoCityGrowth(city, {512, 3, -3}, Economic{100, false}, &effects, turn);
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
    CityGrowth::DoCityGrowth(city, {6 * food_unit - 1, 9, 9}, standard, nullptr, turn);
    Check(stage == 5, "post-growth queries override the initial supplies");

    city = {1, 0};
    turn = {.turn = 50};
    turn.notify = [](WorkerCityID, Notice) { throw std::runtime_error("delivery failed"); };
    CheckThrows<std::runtime_error>([&] {
        CityGrowth::DoCityGrowth(city, {512, 1, 0}, standard, nullptr, turn);
    }, "delivery exception propagates");
    Check(growth.last_food_focus == 50 && growth.last_housing == INT32_MIN &&
          growth.last_low_amenities == INT32_MIN, "interrupted dispatch preserves earlier writes");
    growth.last_starving = INT32_MAX - 1;
    turn = {.turn = 51};
    CityGrowth::DoCityGrowth(city, {513, 3, 1, 25600, INT32_MAX - 256}, standard, nullptr, turn);
    Check(growth.last_starving == INT32_MAX - 1, "positive change skips starvation");
    city = {1, 0};
    growth.last_starving = INT32_MAX - 1;
    CityGrowth::DoCityGrowth(city, {1024, 3, 1, 25600, INT32_MAX - 256}, standard, nullptr, turn);
    Check(growth.last_starving == 51 && growth.GetFood() == 0,
          "wrapped Q8 product is negative and wrapped cooldown expiry is due");
}

void CheckPopulationChanges() {
    c6::City city{1, 3839};
    c6::CityGrowth::AddGrowth(city, 768, standard);
    Check(city.population == 2 && city.growth.GetFood() == 767, "growth preserves fractional carryover");
    c6::CityGrowth::AddGrowth(city, 768, standard);
    Check(city.population == 2 && city.growth.GetFood() == 1535, "growth accumulates food below threshold");

    city = c6::City{1, 0};
    c6::CityGrowth::AddGrowth(city, (15 + 24) * food_unit, standard);
    Check(city.population == 2 && city.growth.GetFood() == 24 * food_unit,
        "carryover may equal the new threshold");
    c6::CityGrowth::AddGrowth(city, 0, standard);
    Check(city.population == 3 && city.growth.GetFood() == 0, "an exact threshold is enough to grow");

    city = c6::City{1, 0};
    c6::CityGrowth::AddGrowth(city, (15 + 24) * food_unit + 1, standard);
    Check(city.population == 2 && city.growth.GetFood() == 23 * food_unit,
        "excess carryover becomes one whole food short of the new threshold");

    city = c6::City{2, food_unit};
    c6::CityGrowth::AddGrowth(city, -2 * food_unit, standard);
    Check(city.population == 1 && city.growth.GetFood() == 13 * food_unit,
        "starvation applies the original delta to the smaller city's threshold");
    c6::CityGrowth::AddGrowth(city, -14 * food_unit, standard);
    Check(city.population == 1 && city.growth.GetFood() == 0, "starvation at population one clears food");

    city = c6::City{5, 1};
    c6::CityGrowth::AddGrowth(city, -100 * food_unit, standard);
    Check(city.population == 4 && city.growth.GetFood() == 0, "starvation removes at most one citizen");
}

void CheckGrowthRollback() {
    c6::City city{2, 1};
    CheckThrows<std::invalid_argument>([&] { c6::CityGrowth::AddGrowth(city, 0, c6::Economic{75}); },
        "unsupported game speed");
    Check(city.population == 2 && city.growth.GetFood() == 1, "invalid speed preserves the city");

    c6::CityGrowth::AddGrowth(city, INT32_MAX, standard);
    Check(city.population == 1 && city.growth.GetFood() == 0,
          "wrapped negative store starves and the wrapped refill clamps at zero");
    city = c6::City{1000, 1};
    const auto threshold_q8 = standard.GetGrowthThreshold(city.population) * food_unit;
    c6::CityGrowth::AddGrowth(city, threshold_q8, standard);
    Check(city.population == 1001 && city.growth.GetFood() == 1, "growth beyond 1000 citizens");
    city = {0, 7 * food_unit};
    c6::CityGrowth::AddGrowth(city, 0, standard);
    Check(city.population == 1 && city.growth.GetFood() == 0, "zero population threshold");
}

void CheckCityCopies() {
    const c6::City original{1, 15 * food_unit - 1};
    auto copy = original;
    c6::CityGrowth::AddGrowth(copy, 1, standard);
    Check(copy.population == 2 && copy.growth.GetFood() == 0, "growth updates the city copy");
    Check(original.population == 1 && original.growth.GetFood() == 15 * food_unit - 1,
        "growth on a copy preserves the original city");
    Check(c6::CityGrowth::GetFoodSurplus(copy, 3 * food_unit, standard) == -food_unit,
        "copied growth reads the copied city's new population");
    Check(c6::CityGrowth::GetFoodSurplus(original, 3 * food_unit, standard) == food_unit,
        "original growth reads the original city's population");
}

void CheckCommand() {
    std::istringstream input("1 3839 100 +768\n");
    std::ostringstream output;
    c6::growth_command(input, output);
    Check(output.str() == "2 767\n", "growth command result");
    std::istringstream overflow("1 2147483647 100 1");
    CheckThrows<std::overflow_error>([&] { c6::growth_command(overflow, output); },
        "standalone driver rejects overflowing stored food");

    for (const auto* text : {
        "0 0 100 1", "2 -1 100 1", "2 0 75 1", "1 0 100", "1 0 100 1 trailing",
        "1 0 100 1\ntrailing", "1+0 100 1", "1 0\n100 1", "1 0 100 2147483648",
    }) {
        std::istringstream invalid(text);
        std::ostringstream result;
        CheckThrows<std::invalid_argument>([&] { c6::growth_command(invalid, result); },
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

#if 0 // XP2 scaffold
// GameCore::City::Citizens
// XP2 test 0x286fd20
void test_0x286fd20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x286fd20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Growth
// XP2 test 0x288c220
void test_0x288c220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x288c220";
}
// XP2 test 0x288c230
void test_0x288c230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x288c230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_XP2
// XP2 test 0x2227980
void test_0x2227980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2227980";
}
// XP2 test 0x22796d0
void test_0x22796d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22796d0";
}
// XP2 test 0x2279700
void test_0x2279700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2279700";
}
// XP2 test 0x2287b70
void test_0x2287b70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2287b70";
}
// XP2 test 0x22279e0
void test_0x22279e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22279e0";
}
// XP2 test 0x22b2920
void test_0x22b2920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22b2920";
}
// XP2 test 0x20a3030
void test_0x20a3030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a3030";
}
// XP2 test 0x231b0b0
void test_0x231b0b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231b0b0";
}
// XP2 test 0x21d5410
void test_0x21d5410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5410";
}
// XP2 test 0x22279f0
void test_0x22279f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22279f0";
}
// XP2 test 0x28696c0
void test_0x28696c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28696c0";
}
// XP2 test 0x2227a00
void test_0x2227a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2227a00";
}
// XP2 test 0x277ebc0
void test_0x277ebc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x277ebc0";
}
// XP2 test 0x21ee370
void test_0x21ee370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ee370";
}
// XP2 test 0x2a3e3f0
void test_0x2a3e3f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e3f0";
}
// XP2 test 0x2227a10
void test_0x2227a10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2227a10";
}
// XP2 test 0x285f830
void test_0x285f830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x285f830";
}
// XP2 test 0x2227a20
void test_0x2227a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2227a20";
}
// XP2 test 0x285f820
void test_0x285f820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x285f820";
}
// XP2 test 0x2227a30
void test_0x2227a30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2227a30";
}
// XP2 test 0x2227a40
void test_0x2227a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2227a40";
}
// XP2 test 0x242d240
void test_0x242d240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242d240";
}
// XP2 test 0x2227a50
void test_0x2227a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2227a50";
}
// XP2 test 0x28e1190
void test_0x28e1190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e1190";
}
// XP2 test 0x2227a60
void test_0x2227a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2227a60";
}
// XP2 test 0x2227a70
void test_0x2227a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2227a70";
}
// XP2 test 0x2dea3d0
void test_0x2dea3d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dea3d0";
}
// XP2 test 0x2227a80
void test_0x2227a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2227a80";
}
// XP2 test 0x21d5400
void test_0x21d5400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5400";
}
// XP2 test 0x2227a90
void test_0x2227a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2227a90";
}
// XP2 test 0x21ee3b0
void test_0x21ee3b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ee3b0";
}
// XP2 test 0x20a12b0
void test_0x20a12b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a12b0";
}
// XP2 test 0x2287b90
void test_0x2287b90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2287b90";
}
// XP2 test 0x20a1270
void test_0x20a1270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a1270";
}
// XP2 test 0x2287bc0
void test_0x2287bc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2287bc0";
}
// XP2 test 0x231b080
void test_0x231b080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231b080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>
// XP2 test 0x2247310
void test_0x2247310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2247310";
}
// XP2 test 0x22481f0
void test_0x22481f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22481f0";
}
// XP2 test 0x22a4500
void test_0x22a4500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22a4500";
}
// XP2 test 0x22fcc80
void test_0x22fcc80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22fcc80";
}
// XP2 test 0x22fccc0
void test_0x22fccc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22fccc0";
}
// XP2 test 0x231dd60
void test_0x231dd60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231dd60";
}
// XP2 test 0x1ffc5e0
void test_0x1ffc5e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1ffc5e0";
}
// XP2 test 0x231dd70
void test_0x231dd70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231dd70";
}
// XP2 test 0x1ffc5f0
void test_0x1ffc5f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1ffc5f0";
}
// XP2 test 0x1fe6ab0
void test_0x1fe6ab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe6ab0";
}
// XP2 test 0x2283720
void test_0x2283720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2283720";
}
// XP2 test 0x2b74a20
void test_0x2b74a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b74a20";
}
// XP2 test 0x1ff90b0
void test_0x1ff90b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1ff90b0";
}
// XP2 test 0x1fe3fa0
void test_0x1fe3fa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe3fa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>
// XP2 test 0x22474c0
void test_0x22474c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22474c0";
}
// XP2 test 0x2247e90
void test_0x2247e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2247e90";
}
// XP2 test 0x22a50d0
void test_0x22a50d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22a50d0";
}
// XP2 test 0x23065c0
void test_0x23065c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23065c0";
}
// XP2 test 0x2306610
void test_0x2306610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2306610";
}
// XP2 test 0x231e520
void test_0x231e520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231e520";
}
// XP2 test 0x2965050
void test_0x2965050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2965050";
}
// XP2 test 0x231e530
void test_0x231e530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231e530";
}
// XP2 test 0x2965060
void test_0x2965060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2965060";
}
// XP2 test 0x29d4460
void test_0x29d4460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d4460";
}
// XP2 test 0x2291a60
void test_0x2291a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2291a60";
}
// XP2 test 0x2306600
void test_0x2306600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2306600";
}
// XP2 test 0x29fb720
void test_0x29fb720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29fb720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project
// XP2 test 0x2241fc0
void test_0x2241fc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2241fc0";
}
// XP2 test 0x227eac0
void test_0x227eac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227eac0";
}
// XP2 test 0x227eba0
void test_0x227eba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227eba0";
}
// XP2 test 0x210e3b0
void test_0x210e3b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x210e3b0";
}
// XP2 test 0x22421d0
void test_0x22421d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22421d0";
}
// XP2 test 0x1fe2770
void test_0x1fe2770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2770";
}
// XP2 test 0x22f1150
void test_0x22f1150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22f1150";
}
// XP2 test 0x1fe2840
void test_0x1fe2840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2840";
}
// XP2 test 0x20e2c50
void test_0x20e2c50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20e2c50";
}
// XP2 test 0x2205d80
void test_0x2205d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2205d80";
}
// XP2 test 0x22421e0
void test_0x22421e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22421e0";
}
// XP2 test 0x20a0f90
void test_0x20a0f90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a0f90";
}
// XP2 test 0x22421f0
void test_0x22421f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22421f0";
}
// XP2 test 0x285f860
void test_0x285f860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x285f860";
}
// XP2 test 0x2205de0
void test_0x2205de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2205de0";
}
// XP2 test 0x285f870
void test_0x285f870() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x285f870";
}
// XP2 test 0x2242200
void test_0x2242200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2242200";
}
// XP2 test 0x2205e20
void test_0x2205e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2205e20";
}
// XP2 test 0x1fe2780
void test_0x1fe2780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2780";
}
// XP2 test 0x2242210
void test_0x2242210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2242210";
}
// XP2 test 0x277ea20
void test_0x277ea20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x277ea20";
}
// XP2 test 0x2205e80
void test_0x2205e80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2205e80";
}
// XP2 test 0x21d60e0
void test_0x21d60e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d60e0";
}
// XP2 test 0x2242220
void test_0x2242220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2242220";
}
// XP2 test 0x2205ea0
void test_0x2205ea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2205ea0";
}
// XP2 test 0x2205f00
void test_0x2205f00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2205f00";
}
// XP2 test 0x2205f70
void test_0x2205f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2205f70";
}
// XP2 test 0x2205fe0
void test_0x2205fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2205fe0";
}
// XP2 test 0x2206050
void test_0x2206050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2206050";
}
// XP2 test 0x1fe4b30
void test_0x1fe4b30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe4b30";
}
// XP2 test 0x21d5fc0
void test_0x21d5fc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5fc0";
}
// XP2 test 0x22060c0
void test_0x22060c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22060c0";
}
// XP2 test 0x2206100
void test_0x2206100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2206100";
}
// XP2 test 0x29e1310
void test_0x29e1310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29e1310";
}
// XP2 test 0x2206170
void test_0x2206170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2206170";
}
// XP2 test 0x20a0f80
void test_0x20a0f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a0f80";
}
// XP2 test 0x2242240
void test_0x2242240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2242240";
}
// XP2 test 0x1fe2850
void test_0x1fe2850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2850";
}
// XP2 test 0x2242260
void test_0x2242260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2242260";
}
// XP2 test 0x2206190
void test_0x2206190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2206190";
}
// XP2 test 0x20a0fa0
void test_0x20a0fa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a0fa0";
}
// XP2 test 0x2242280
void test_0x2242280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2242280";
}
// XP2 test 0x21d5fd0
void test_0x21d5fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5fd0";
}
// XP2 test 0x229aee0
void test_0x229aee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x229aee0";
}
// XP2 test 0x21d6080
void test_0x21d6080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d6080";
}
// XP2 test 0x229b260
void test_0x229b260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x229b260";
}
// XP2 test 0x1fe28a0
void test_0x1fe28a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe28a0";
}
// XP2 test 0x229b320
void test_0x229b320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x229b320";
}
// XP2 test 0x1fe28d0
void test_0x1fe28d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe28d0";
}
// XP2 test 0x229b350
void test_0x229b350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x229b350";
}
// XP2 test 0x1fe28f0
void test_0x1fe28f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe28f0";
}
// XP2 test 0x229b380
void test_0x229b380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x229b380";
}
// XP2 test 0x21d5ff0
void test_0x21d5ff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5ff0";
}
// XP2 test 0x229b3b0
void test_0x229b3b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x229b3b0";
}
// XP2 test 0x1fe28c0
void test_0x1fe28c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe28c0";
}
// XP2 test 0x229b3e0
void test_0x229b3e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x229b3e0";
}
// XP2 test 0x1fe28e0
void test_0x1fe28e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe28e0";
}
// XP2 test 0x229b410
void test_0x229b410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x229b410";
}
// XP2 test 0x285f7a0
void test_0x285f7a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x285f7a0";
}
// XP2 test 0x229b440
void test_0x229b440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x229b440";
}
// XP2 test 0x285f750
void test_0x285f750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x285f750";
}
// XP2 test 0x229b730
void test_0x229b730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x229b730";
}
// XP2 test 0x231d560
void test_0x231d560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231d560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Economic::Instance
// XP2 test 0x2be5c70
void test_0x2be5c70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be5c70";
}
// XP2 test 0x2be2e10
void test_0x2be2e10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2e10";
}
// XP2 test 0x2be2de0
void test_0x2be2de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2de0";
}
// XP2 test 0x2be2e00
void test_0x2be2e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2e00";
}
// XP2 test 0x2be5c90
void test_0x2be5c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be5c90";
}
// XP2 test 0x2be2e70
void test_0x2be2e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2e70";
}
// XP2 test 0x2be2e30
void test_0x2be2e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2e30";
}
// XP2 test 0x2be2e40
void test_0x2be2e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2e40";
}
// XP2 test 0x2be36f0
void test_0x2be36f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be36f0";
}
// XP2 test 0x2be3930
void test_0x2be3930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be3930";
}
// XP2 test 0x2be52f0
void test_0x2be52f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be52f0";
}
// XP2 test 0x2be5300
void test_0x2be5300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be5300";
}
// XP2 test 0x2be5350
void test_0x2be5350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be5350";
}
#endif // XP2 scaffold
