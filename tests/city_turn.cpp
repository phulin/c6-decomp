#include "c6/city_turn.hpp"
#include "c6/city_requirements.hpp"
#include "c6/city_operation_requests.hpp"
#include "c6/production_stream.hpp"
#include "c6/messages.hpp"
#include "c6/city_yield.hpp"
#include "c6/identity.hpp"
#include "c6/initialization.hpp"
#include "c6/governor_effects.hpp"
#include "c6/plot_yield.hpp"
#include "c6/score.hpp"
#include "c6/turn.hpp"
#include "c6/religion.hpp"
#include "c6/upkeep.hpp"

#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string_view>

namespace {

using namespace c6;

void check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void test_buyable_plots() {
    const Map map(12, 9, false, false);
    const auto center = map.GetPlotIndex(5, 4);
    std::vector<CulturePlot> plots(map.GetPlotCount());
    PlotInfluence rules{plots, center, 2, 7, {1, 10, 12, 6, -3, -5, -7, -1}, 45};
    CityCulture culture;
    const auto choices = [&] {
        std::vector<std::int32_t> result;
        culture.GetBuyablePlotList(map, rules, result);
        return result;
    };
    plots[center] = {2, 8};
    check(choices().empty(), "different city");
    plots[center] = {3, 7};
    check(choices().empty(), "different owner");
    plots[center] = {2, 7};
    const auto west = center - 1, east = center + 1;
    check(choices() == std::vector<int>{west, center + 11, center - 13,
          center + 12, center - 12, east}, "candidate order");
    rules.costs.distance_multiplier = std::numeric_limits<std::int32_t>::max();
    check(choices().empty(), "signed base score filter");
    rules.costs.distance_multiplier = 10;
    for (auto id : {center + 11, center - 13, center + 12, center - 12}) {
        plots[id].owner = 4;
    }
    plots[west].water = true;
    plots[west].visible_resource = true;
    plots[east].improvement = 4;
    check(choices() == std::vector<int>{west}, "visible resource bypasses water");
    plots[west].improvement = 45;
    check(choices() == std::vector<int>{east}, "camp adds ring penalty");
    plots[west].natural_wonder = true;
    constexpr std::int32_t yields[] = {1, 2};
    plots[west].yields = yields;
    check(choices() == std::vector<int>{west, east}, "wonder plus yields tie");
    plots[east + 1].natural_wonder = true;
    plots[east + 1].visible_resource = true;
    plots[west - 1].natural_wonder = true;
    check(choices() == std::vector<int>{east}, "adjacent visible resource");
    plots[east + 1].owner = 5;
    check(choices() == std::vector<int>{west}, "owned neighbor excluded");

    for (auto& plot : plots) {
        plot = {2, 7};
    }
    rules.costs.max_distance = 4;
    plots[center - 4] = {.visible_resource = true, .water = true};
    plots[center + 4] = {.improvement = 4};
    check(choices() == std::vector<int>{center - 4}, "distant resource bypasses ring penalty");
    plots[center + 4].natural_wonder = true;
    plots[center + 4].yields = yields;
    check(choices() == std::vector<int>{center + 4}, "distant resource carries no resource bonus");

    const Map cylinder(2, 3, true, false);
    plots.assign(cylinder.GetPlotCount(), CulturePlot{.owner = 3});
    plots[2] = {2, 7};
    plots[3] = {};
    rules.plots = plots;
    rules.costs.max_distance = 1;
    rules.center = 2;
    std::vector<int> wrapped{99};
    culture.GetBuyablePlotList(cylinder, rules, wrapped);
    check(wrapped == std::vector<int>{3, 3}, "retain tied wrapped candidates");
}

void test_border_queries() {
    Map map(8, 6, true, false);
    Random rng;
    rng.Initialize(1);
    BorderExpansion border{map, rng};
    border.first_cost = 7;
    border.later_multiplier = 3;
    border.later_exponent = 1.5f;
    CityCulture culture;
    check(culture.GetCultureCostNextPlot(border, Economic{100}) == 7, "first plot");
    bool rejected = false;
    try { (void)culture.GetTurnsLeft(border, Economic{100}); }
    catch (const std::logic_error&) { rejected = true; }
    check(rejected && !rng.calls, "no city or yield provider");
    culture.plots_from_culture = 2;
    check(culture.GetCultureCostNextPlot(border, Economic{100}) == 21 &&
          culture.GetCultureCostNextPlot(border, Economic{67}) == 14, "truncate before speed");
    culture.plots_acquired = 19;
    check(culture.GetNextPlot() == -1 && culture.GetCurrentCityCulture() == 0, "empty culture");
    culture.stored_q8 = 18 * 256 - 1;
    culture.next_plot = 0;
    check(culture.GetNextPlot() == 0 && culture.GetCurrentCityCulture() == 4607 && !rng.calls,
          "read cached plot zero and fractional culture without rolling");
    border.culture_yield_q8 = [] { return 384; };
    check(culture.GetTurnsLeft(border, Economic{100}) == 3, "fractional turn rounded up");
    ++culture.stored_q8;
    culture.ChangeBorderExpansionModifier(-20);
    check(culture.GetTurnsLeft(border, Economic{100}) == 2, "estimate uses the unmodified rate");
    border.culture_yield_q8 = [] { return 0; };
    check(culture.GetTurnsLeft(border, Economic{100}) == -1 && !rng.calls, "no culture, no draw");
    culture.ChangeBorderExpansionModifier(5);
    check(culture.GetBorderExpansionModifier() == -15, "border modifier");
    culture.SetNoCultureBorderExpansion(true);
    check(culture.GetNoCultureBorderExpansion(), "disabled border");
    culture.SetNoCultureBorderExpansion(false);
    check(!culture.GetNoCultureBorderExpansion(), "enabled border");

    std::vector<std::int32_t> plots;
    border.buyable_plots = [&] { return plots; };
    check(!culture.GetNextBuyablePlot(border) && rng.calls == 0, "empty border list");
    plots = {2};
    check(culture.GetNextBuyablePlot(border) == map.GetPlot(2) && rng.seed == 0x41c67ea6 &&
          rng.calls == 1, "single candidate still draws");
    plots = {2, 8, 19};
    check(culture.GetNextBuyablePlot(border) == map.GetPlot(8) && rng.seed == 0x967eb0e7 &&
          rng.calls == 2, "candidate order");
    plots.assign(65536, 3);
    plots.front() = 4;
    check(culture.GetNextBuyablePlot(border) == map.GetPlot(4) && rng.seed == 0x2781e494 &&
          rng.calls == 3, "16-bit random bound");
}

void test_borders() {
    Map map(8, 6, true, false);
    Random rng;
    rng.Initialize(1);
    BorderExpansion border{map, rng};
    CityCulture culture{.stored_q8 = 1000, .next_plot = 5};
    constexpr Economic speed{100};
    const auto expand = [&] { culture.DoBorderExpansion(border, speed); };
    expand();
    border.capability = true;
    expand();  // Unresolved level.
    border.can_annex = true;
    border.has_city = false;
    expand();
    border.has_city = true;
    culture.SetNoCultureBorderExpansion(true);
    expand();
    check(culture.stored_q8 == 1000 && culture.next_plot == 5 && !rng.calls, "border gates");

    culture.SetNoCultureBorderExpansion(false);
    border.can_annex = false;
    int queries = 0;
    std::vector<std::int32_t> plots{6};
    border.buyable_plots = [&] {
        ++queries;
        return plots;
    };
    expand();
    check(culture.GetCurrentCityCulture() == 1000 && culture.GetNextPlot() == 6 && rng.calls == 1,
          "level without annexation refreshes next plot");

    border.can_annex = true;
    border.culture_yield_q8 = [] { return 101; };
    border.first_cost = 5;
    border.later_multiplier = 1;
    border.later_exponent = 1.0f;
    culture.ChangeBorderExpansionModifier(25);
    expand();
    check(culture.stored_q8 == 1126 && queries == 2 && rng.calls == 2, "fractional culture");
    border.owner = [](int id) {
        check(id == 6, "cached plot");
        return -1;
    };
    border.culture_yield_q8 = [] { return 160; };
    border.annex = [&](PlotCoord coord) {
        check(coord == map.GetPlotXY(6) && culture.stored_q8 == 46 &&
              culture.plots_from_culture == 0 && rng.calls == 2, "cost before annex, count after");
        plots = {4};
    };
    expand();
    check(culture.plots_from_culture == 1 && culture.next_plot == 4 && rng.calls == 3,
          "refresh after valid cached annex");
    border.owner = [](int) { return 7; };
    border.culture_yield_q8 = [] { return 0; };
    culture.stored_q8 = 20 * 256;
    plots = {3, 5, 7};
    border.annex = [&](PlotCoord coord) {
        check(coord == map.GetPlotXY(7) && rng.seed == 0xc46b9b3d, "replace owned cache");
        plots = {9};
    };
    expand();
    check(culture.plots_from_culture == 2 && culture.stored_q8 == 14 * 256 &&
          culture.next_plot == 9 && rng.calls == 5, "one annex and two rolls");
    plots.clear();
    culture.next_plot = 900;
    expand();
    check(culture.plots_from_culture == 2 && culture.next_plot == -1 && culture.stored_q8 == 7 * 256 &&
          queries == 7 && rng.calls == 5, "missing plot consumes culture, no rolls");
    expand();
    check(culture.stored_q8 == 0 && queries == 9 && rng.calls == 5, "exact threshold");
}

void test_defenses() {
    CityBuildings buildings;
    buildings.entries = {{1}, {2, 0, true}, {-1}, {0}};
    const std::optional<std::int32_t> hp[] = {90, 70, 55, std::nullopt};
    CityDefenses defenses{.building_hit_points = hp};
    CityCombat city;
    city.ChangeHitPointsModifier(-10);
    city.ChangeRangedStrikeStrengthModifier(3);
    city.ChangeAttacksPerTurn(2);
    check(city.GetHitPointsModifier() == -10 && city.GetRangedStrikeStrengthModifier() == 3 &&
          city.GetAttacksPerTurn() == 3, "combat modifier updates");
    const auto outer = [&] { return city.GetOuterDefenseHitPoints(defenses, buildings); };
    check(outer() == 150, "owned building defenses include pillaged");
    defenses.urban_defenses = 400;
    check(outer() == 390, "owner override");
    defenses.free_cities = true;
    check(outer() == 150, "missing free city");
    defenses.free_city_defenses = 5;
    check(outer() == 0, "negative clamp");
    defenses.free_city_defenses = 300;
    check(outer() == 290, "free city override");

    DistrictCombat district{200, 23, 150, 4};
    const auto unknown = static_cast<Defense>(0);
    check(district.GetDamage(Defense::garrison) == 23 && district.GetDamage(Defense::outer) == 150 &&
          district.GetDamage(unknown) == 0, "defense damage routing");
    check(district.GetMaxDamage(Defense::garrison, 230) == 200 &&
          district.GetMaxDamage(Defense::outer, 230) == 230 &&
          district.GetMaxDamage(unknown, 230) == 0, "max damage routing");
    check(!district.HasWalls(150) && district.HasWalls(151), "wall threshold");
    check(district.GetAttackStrength(true, 150, 15, city) == 18 * 256 &&
          district.GetAttackStrength(false, 150, 15, city) == 0 &&
          district.GetAttackStrength(false, 151, 15, city) == 18 * 256, "wall strength gate");
    check(!district.CanAttack(150, 15, city) && !district.CanAttack(151, -3, city) &&
          district.CanAttack(151, -2, city), "strict positive strength");
    district.Restore(150, 15, city);
    check(district.attacks_remaining == 4, "disabled district retains attacks");
    district.has_city = false;
    district.Restore(151, 15, city);
    check(district.attacks_remaining == 4, "missing city");
    district.has_city = true;
    district.Restore(151, 15, city);
    check(district.attacks_remaining == 3, "attack count replaced");
    DistrictCombat other;
    check(other.GetMaxDamage(Defense::outer, 400) == 0 && !other.HasWalls(400), "no garrison HP");
    other.hit_points = 0;
    check(other.GetMaxDamage(Defense::outer, 400) == 0, "zero garrison HP");
    const std::uint32_t ids[] = {12, 1, 9};
    defenses.districts = ids;
    district.attacks_remaining = 0;
    std::vector<std::uint32_t> order;
    defenses.find_district = [&](auto id) -> DistrictCombat* {
        order.push_back(id);
        if (id == 9) {
            check(district.attacks_remaining == 3, "restore before next lookup");
            return &other;
        }
        return id == 12 ? &district : nullptr;
    };
    city.Restore(defenses, buildings);
    check(order == std::vector<std::uint32_t>{12, 1, 9} && other.attacks_remaining == 0,
          "district order and holes");
}

void test_power_construction() {
    const WorkerCityID invalid{-1, UINT32_MAX};
    check(FreePowerSource{} == FreePowerSource{0, -1, 0, PlotCoord::Default()}, "empty free source");
    check(TemporaryPowerSource{} == TemporaryPowerSource{0, -1, invalid}, "empty temporary source");
    check(GeneratedPowerSource{} == GeneratedPowerSource{0, -1, 0, invalid, PlotCoord::Default()},
          "empty generated source");
    const GeneratedPowerSource original{-129, 3, 511, {2, 0x80000003u}, {7, 9}};
    GeneratedPowerSource copy(original);
    check(copy == original, "generated source copy retains fractional fuel and recipient");
    GeneratedPowerSource moved(std::move(copy));
    check(moved == original && copy == original, "move preserves value fields on both sides");
    GeneratedPowerSource assigned, transferred;
    check(&(assigned = original) == &assigned && assigned == original, "generated source copy assignment");
    check(&(transferred = std::move(assigned)) == &transferred && transferred == original &&
          assigned == original, "generated source move assignment retains source values");
    const auto power = CityPower::Construct();
    check(!power.parent && !power.free_q8 && !power.temporary_q8 && !power.required_q8 &&
          !power.required_from_modifiers_q8 && !power.ever_powered && !power.free_percent &&
          !power.last_notification_turn && power.free_sources.empty() && power.temporary_sources.empty() &&
          power.generated_sources.empty() && power.sources.empty(), "power defaults before initialization");
}

void test_power_sources() {
    RequiredPowerSource row{-1, 2, -1};
    check(row.amount_q8 == -1 && row.Matches(2, -1) && !row.Matches(2, 5) && !row.Matches(-1, 2),
          "source identity");
    CityPower power;
    power.ChangeRequiredPower(100, 3, 2);
    power.ChangeRequiredPower(0, -1, -1);
    check(power.sources.empty() && power.GetRequiredPower() == 0, "invalid and zero demand");
    power.ChangeRequiredPower(250, 3, -1);
    power.ChangeRequiredPower(150, -1, 3);
    power.ChangeRequiredPower(-300, 3, -1);
    power.ChangeRequiredPower(-1, -1, -1);
    check(power.sources == std::vector<RequiredPowerSource>{{0, 3, -1}, {150, -1, 3}, {0, -1, -1}} &&
          power.GetRequiredPower() == 99, "independent demand and source clamps");
    power.ChangeRequiredPower(-200, -1, 3);
    check(!power.GetRequiredPower() && power.sources.size() == 3, "retain zero source");
    power.ChangeRequiredPower(std::numeric_limits<std::int32_t>::max(), 3, -1);
    power.ChangeRequiredPower(1, 3, -1);
    check(!power.GetRequiredPower() && !power.sources[0].amount_q8, "wrap before clamp");
    power.free_q8 = 257;
    power.temporary_q8 = 3;
    power.free_percent = -10;
    check(power.GetFreePower() == 257 && power.GetModifiedFreePower() == -10, "negative ignored");
    power.free_percent = 25;
    power.ChangeRequiredPower(300, 1, -1);
    check(power.GetFreePower() == 321 && power.GetTemporaryPower() == 3 &&
          power.GetMissingPower() == -24, "fractional free power and surplus");
    power.ResetRequiredPower();
    check(!power.GetRequiredPower() && power.sources.empty() && power.GetMissingPower() == -324,
          "reset demand only");
}

void test_power_activation() {
    CityBuildings buildings;
    buildings.entries = {{1}, {1, 0, true}, {-1}, {1}};
    CityBuildQueue queue;
    queue.entries.push_back({{ProductionKind::project, 3}});
    const BuildingPower rows[] = {{3, 3}, {0, 2}, {1, 2}, {2, 4}, {-1, 5}, {0, -2}, {3, 1}};
    ProjectPower projects[] = {{3, 2, std::nullopt}};
    PowerRules rules{.buildings = rows, .projects = projects};
    PowerContext context{buildings, queue, rules};
    CityPower power{.free_q8 = 256, .required_q8 = 900, .required_from_modifiers_q8 = 1};
    check(!power.IsFullyPoweredByActiveProject(context) && !power.IsFullyPowered(context),
          "missing override");
    projects[0].fully_powered = false;
    check(!power.IsFullyPoweredByActiveProject(context), "false override");
    projects[0].fully_powered = true;
    check(power.IsFullyPoweredByActiveProject(context) && power.IsFullyPowered(context),
          "project power override");
    queue.entries.front().item.index = 5;
    check(!power.IsFullyPoweredByActiveProject(context), "missing project");
    queue.entries.front().item.index = 3;
    std::vector<bool> signals;
    int reports = 0;
    rules.signal = [&](bool first) {
        if (signals.empty()) {
            check(!power.ever_powered && first && power.GetRequiredPower() == 2049,
                  "signal before history update");
        }
        signals.push_back(first);
    };
    rules.report = [&](auto event) {
        check(event == 0xd210fbfbu && power.ever_powered, "power report order");
        ++reports;
    };
    power.DoTurnActivate(context);
    check(power.sources == std::vector<RequiredPowerSource>{
              {1024, 3, -1}, {512, 0, -1}, {512, -1, 3}, {1, -1, -1}},
          "definition order, duplicates, project and modifiers");
    power.RecalculatePower(context);
    check(signals == std::vector<bool>{true, false} && reports == 2,
          "old shortage sampled after demand reset, independent of project override");

    rules.signal = [&](bool first) {
        check(!first, "repeated first power");
        power.temporary_q8 = 1793;
    };
    power.RecalculatePower(context);
    check(power.GetMissingPower() == 0 && reports == 2, "shortage resampled after signal");
    rules.major = false;
    power.RecalculatePower(context);
    check(power.sources.empty() && power.GetRequiredPower() == 0 && power.IsFullyPowered(context),
          "nonmajor skips power requirements");
    rules.major = true;
    rules.signal = {};
    power.ever_powered = false;
    power.RecalculatePower(context);
    check(!power.ever_powered, "no game leaves power history untouched");

    int count = 0;
    rules.signal = [&](bool) { ++count; };
    power.ChangeRequiredPowerFromModifiers(0, context);
    check(count == 0, "zero demand modifier");
    power.ChangeRequiredPowerFromModifiers(-4, context);
    check(count == 1 && !power.required_from_modifiers_q8 && power.GetRequiredPower() == 2048,
          "demand modifier clamp and rebuild");
    power.ChangeModifiedFreePower(0, context);
    power.ChangeModifiedFreePower(50, context);
    check(count == 3 && power.GetFreePower() == 384, "free modifier always rebuilds");
}

// One live city in the player manager's activation loop. The test binds
// PlayerUpkeep and supplies the remaining external manager calls.
struct Owner final : ActivationEffects {
    Owner(CityTurnState& state, const CityTurnInputs& inputs) : manager{&state}, inputs(inputs) {}

    CityTurnManager manager;
    const CityTurnInputs& inputs;
    ActivationCity record{0, -1};
    const Id id = 9;
    std::vector<std::string_view> trace;
    bool unused = false;

    void Run(ActivationStep step) override {
        if (step == ActivationStep::resource_maintenance) {
            trace.push_back("maintenance");
        }
    }
    void CalculateScore(bool) override {}
    void ActivateAIControl(bool) override {}
    std::span<const Id> CityOrder() const override { return {&id, 1}; }
    ActivationCity* FindCity(Id key) override { return key == id ? &record : nullptr; }
    void ActivateCity(Id) override { manager.DoTurnActivate(inputs); }
    void TransferCityByCulturalIdentity(Id key, std::int32_t target) override {
        check(key == id && target == 2, "deferred transfer");
        trace.push_back("transfer");
    }
    std::span<const Id> UnitOrder() const override { return {}; }
    void TurnStartCheck(Id) override {}
    void CheckPromoteNotification(Id) override {}
    bool& ProcessedTurn(Id) override { return unused; }
    void ReportAttacksRemaining(Id, std::int32_t) override {}
    void ReportProcessedTurn(Id) override {}
    std::span<const Id> FormationOrder() const override { return {}; }
    void Send(movement::Event) override {}
};

struct ReligionEvents final : religion::Effects, religion::FaithEffects {
    std::vector<int> balances;
    bool CanTrain(unsigned, int) override { return false; }
    bool CanConstruct(unsigned, int) override { return false; }
    int PurchaseCost(unsigned, religion::FaithItem, int, int) override { return 0; }
    void NotifyPurchase(int, religion::FaithItem, int) override { throw std::runtime_error("purchase"); }
    void Notify(int, religion::FaithNotice) override {}
    void PurchaseSignal(int, int, int) override {}
    void BalanceSignal(int id, int value) override {
        check(id == 0, "wrong player faith signal");
        balances.push_back(value);
    }
    void Report(int, religion::FaithReport) override {}
    int reports = 0;
    void GiveFreeTokenToPlayer(int, int) override { throw std::runtime_error("unexpected envoy"); }
    void CityChangedReligion(religion::CityReligion&, int previous, int current) override {
        check(previous == -1 && current == -1, "unexpected Granary conversion");
    }
    void ReportReligion(const religion::CityReligion&, int) override {}
    void PlayerSignal(int, int, int) override {}
    void SetHasCityConvertedBy(int, int, const religion::CityReligion&) override {
        throw std::runtime_error("unexpected conversion");
    }
    void ReportFollowers(const religion::CityReligion& city) override {
        check(city.GetNumFollowers(-1) == 2, "follower report must follow recomputation");
        ++reports;
    }
    bool ReligiousAlliance(int, int) const override { return false; }
    int TradePressure(const religion::CityReligion&, const religion::CityReligion&, int,
                      bool) const override { return 0; }
};

// A single human city. All player hooks must go through the bound manager.
struct CityGame final : TurnEffects {
    Processor turns;
    messages::Manager queue;
    messages::Context context{queue, turns, *this};
    int completions = 0;

    explicit CityGame(PlayerTurnManager& player) {
        turns.players[0] = {.valid = true, .alive = true, .human = true, .major = true};
        managers[0] = &player;
        queue.Initialize();
        queue.BindTurns(turns, *this);
        context.broadcast = [&](std::string_view packet) { queue.QueueMessage(0, packet); };
    }

    void BeginPlayerTurn(int) override { throw std::logic_error("missing player manager"); }
    void BeginWorldTurn(int) override {}
    void BeginPhase(int) override {}
    void DoTurnActivate(int, bool) override { throw std::logic_error("unbound activation"); }
    void DoTurn(int) override { throw std::logic_error("unbound player turn"); }
    void DoInactiveAITurn(int) override {}
    void ReportTurn(TurnReport) override {}
    int EndTurnBlockingState(int, bool) override { return -1; }
    bool IsDoneTurn(int) override { return false; }
    void DoSetTurnComplete(int, std::uint32_t) override { throw std::logic_error("unbound completion"); }
    bool DoAutomation(int) override { return false; }
    void DoTurnDeactivate(int) override { throw std::logic_error("unbound deactivation"); }
    void EndPhase(int) override {}
    void EndPlayerTurn(int) override { throw std::logic_error("unbound player end"); }
    void StartEndTurnTimer() override {}
    double EndTurnSeconds() const override { return 0; }
    void ReportRound(RoundReport) override {}
    void BroadcastGameTurnComplete(GameTurnComplete packet) override {
        ++completions;
        context.BroadcastMessage(packet);
    }
    void EndWorldTurn(int) override {}
    bool TestAutoPlayEndTurn() override { return false; }
    void ProcessPendingDiplomacy() override {}

    void activate(int expected_turn) {
        turns.Update(*this);
        check(turns.turn == expected_turn && turns.players[0].NeedsTurnActivateUpdate(),
              "begin turn precedes city upkeep");
        turns.Update(*this);
        check(turns.PlayerDecisionReady(0, context.HasPendingMessages(), false), "player can give orders");
    }
};

void test_granary() {
    constexpr int monument = 0, palace = 1, granary = 3, center = 502;
    Map map(44, 26, true, false);
    Random rng;
    rng.Initialize(1);
    BorderExpansion border{map, rng, true, true, true, 10, 3, 1.5f};
    City city{1, 3839};
    CityBuildQueue queue;
    CityCitizens citizens;
    CityBuildings buildings;
    buildings.entries.resize(4);
    buildings.SetBuildingLocation(palace, center);
    buildings.SetEraCreatedToGameEra(palace, 0);
    BuildingStats stats;
    stats.counts.resize(4);
    BuildingCompletion completion{buildings, 0, &stats};
    CityTurnInputs inputs{completion, border, {}, {}};
    inputs.production = {.cost = 65, .type_hash = 0xd26a83b4u};
    BuildingWork work{.center = center};
    completion.work = &work;
    const std::uint32_t hashes[]{0x874bf3a0u, 0x9010, 0x9011, inputs.production.type_hash};
    const ProductionStream stream{map, {hashes}};
    CityBuildQueue previous;
    previous.Reset({4, 0, 0, 0, 0});
    previous.entries.push_back({{ProductionKind::building, granary}});
    check(!previous.AddProgress(inputs.production, 16639, &completion), "preload Granary");
    std::stringstream first_save;
    stream.Write(first_save, previous);
    stream.Read(first_save, queue);
    check(queue.GetCurrentBuildProgress() == 16639 && queue.GetConstructionPlot(granary) == center &&
          !queue.pending_front && rng.calls == 0, "restore Granary progress and construction without starting again");

    GrowthBuilding rows[4]{};
    rows[palace] = {.housing = 1, .entertainment = 2};
    rows[granary] = {.housing = 2};
    inputs.growth.buildings = rows;
    inputs.growth.housing.fresh_water = true;
    citizens.plots.resize(3);

    CityTurnState state{city, queue, citizens};
    Owner owner{state, inputs};
    movement::Player player;
    research::GameTechs technology;
    research::PlayerTechs techs{technology};
    civics::GameCulture culture;
    civics::PlayerCulture civics{culture};
    Treasury treasury{0};
    treasury.SetGoldBalance(2560);
    CityGold yields[1]{};
    influence::PlayerInfluence envoys;
    PlayerResources resources{Economic{100}, {}};
    PlayerUpkeep upkeep{technology, techs, treasury, culture, civics, envoys, resources};
    upkeep.gold.cities = yields;
    const score::CityView owned[]{{city, buildings}};
    const score::BuildingDefinition definitions[4]{};
    const score::Player empire{.id = 0, .cities = owned, .building_definitions = definitions,
                               .game_culture = &culture, .culture = &civics, .techs = &techs};
    score::Scoring scoring{empire};
    upkeep.scoring = &scoring;
    upkeep.turn = 1;
    PlayerTurnManager turn{player, owner, &upkeep};

    ReligionEvents events;
    religion::PlayerReligion founder{0};
    religion::CityView view{city, founder, map.GetPlotXY(center)};
    religion::CityReligion belief{&view};
    belief.entries = {{-1, 1, 12800, 0, true}};
    religion::CityReligion* live[] = {&belief};
    religion::GameReligion religions{map, events, {}, {}, live, live};
    world::Religion world_faith;
    religion::FaithCity faith_cities[]{{owner.id}};
    upkeep.faith.emplace(founder, religions,
                        religion::FaithInputs{world_faith, true, false, false, faith_cities}, events);
    namespace py = plot_yield;
    py::Definitions defs{{0, 1, 2, 3, 4, 5}};
    defs.yields = {{py::food}, {py::production}, {py::gold}, {py::science}, {py::culture}, {py::faith}};
    defs.terrains = {{111}, {112}};
    defs.terrain_changes = {{111, {py::food, 1}}, {112, {py::food, 2}}, {112, {py::production, 1}}};
    defs.districts = {{py::city_center}};
    py::Rules rules{map, defs};
    py::Player ruler;
    rules.players.slots[0] = {0, &ruler};
    py::DistrictState capital{0, true};
    constexpr int indices[]{center, center - 1, center + 1};
    WorkerPlot plots_for_work[3]{};
    for (int i = 0; i < 3; ++i) {
        auto& plot = rules.plots[indices[i]];
        plot.terrain = i == 0 ? 0 : 1;
        plot.owner = 0;
        plot.city_id = owner.id;
        plots_for_work[i].owner = 0;
        plots_for_work[i].location = map.GetPlotXY(indices[i]);
    }
    rules.plots[center].district = &capital;
    py::CityState capital_state{{0, owner.id}, center, &buildings};
    capital_state.plots.assign(std::begin(indices), std::end(indices));
    CityYields rates{city, citizens, queue, rules, capital_state};
    const auto& types = defs.types;
    rates.buildings.resize(4);
    rates.buildings[palace].changes = {{types.production, 2}, {types.culture, 1}, {types.gold, 5},
                                       {types.science, 2}};
    rates.buildings[granary].changes = {{types.food, 1}};
    rates.religion = &belief;
    rates.effects[types.faith].extra_per_population_q8 = 128;
    rates.effects[types.gold].change = 2;
    yields[0].rates = &rates;
    faith_cities[0].rates = &rates;
    const CityYields* current_cities[]{&rates};
    great_people::GreatPeople people;
    people.classes.resize(1);
    people.present = {{0}};
    people.faith_per_unused_point = 0.5f;
    great_people::Player patron{.id = 0, .alive = true, .can_earn_great_people = true};
    great_people::GreatPeoplePoints points{people, &patron};
    points.SetBonusPointsPerTurn(0, 256);
    upkeep.great_people.emplace(points, types);
    upkeep.science.cities = current_cities;
    upkeep.culture_turn.yield.cities = current_cities;
    inputs.yields = &rates;
    constexpr WorkerYield worker_yields[]{{0}, {1}, {2}, {3}, {4}, {5}};
    PopulationEffects population{citizens, {.city = {0, owner.id}, .plots = plots_for_work,
                                          .yields = worker_yields}};
    population.workers.get_yield = py::WorkerQuery{rules, plots_for_work};
    population.workers.food_surplus_q8 = [&] {
        if (!owner.trace.empty() && owner.trace.back() == "identity") {
            owner.trace.push_back("citizens");
        }
        return CityGrowth::GetFoodSurplus(city, state.ResolveGrowth(inputs).food_yield_q8,
                                          completion.economic);
    };
    population.religion = [&](City& changed, int delta) {
        check(&changed == &city && delta == 1 && citizens.assigned == 2,
              "population and workers before religious pressure");
        belief.DoPopulationChange(delta, religions);
        owner.trace.push_back("religion");
    };
    inputs.population = &population;
    citizens.DoFoundCity(city, population.workers);
    check(citizens.GetPlotIndexWorkers(1) == 1 && !citizens.GetPlotIndexWorkers(2),
          "first worker breaks yield ties in city order");
    state.SetProjectProduction(true);
    check(state.GetProjectProduction(), "set project production");
    const auto before = state.ResolveGrowth(inputs);
    check(before.food_yield_q8 == 1024 && before.housing == 6 && before.amenities == 2 &&
          rates.GetProductionYield() == 1024 && queue.GetConstructionPlot(granary) == center,
          "Palace and first worker before completion");
    rates.project = 0x1234;
    rates.effects[types.food].project_q8 = 123;

    bool first = true;
    border.culture_yield_q8 = [&] {
        const auto growth = state.ResolveGrowth(inputs);
        check(city.population == 2 && city.growth.GetFood() == (first ? 767 : 1535) &&
              growth.food_yield_q8 == 1792 && growth.housing == 8 &&
              buildings.HasBuilding(granary) && queue.overflow_q8 == (first ? 1023 : 0),
              "border sees completed queue and growth");
        owner.trace.push_back("culture");
        return 256;
    };
    std::vector<CulturePlot> plots(map.GetPlotCount());
    plots[center] = {0, 9};
    plots[503].visible_resource = true;
    const PlotInfluence influence{plots, center, 0, 9, {1, 10, 12, 6, -3, -5, -7, -1}, 45};
    border.buyable_plots = [&] {
        std::vector<int> result;
        state.culture.GetBuyablePlotList(map, influence, result);
        return result;
    };
    identity::CulturalIdentity loyalty{city, 0, map.GetPlotXY(center), 0};
    identity::Player players[]{{.id = 0}, {.id = 2, .major = false, .free_cities = true}};
    const identity::CulturalIdentity* sources[]{&loyalty};
    identity::Context context{.map = &map, .alive = players, .cities = sources};
    requirements::CitySignals signals;
    requirements::CityView requirement_city{owner.id, loyalty};
    requirements::Parameters params{std::make_shared<requirements::Definition>(), {},
                                    std::make_shared<requirements::ModifierObject>()};
    requirements::CityQueries queries{signals,
        [&](const requirements::Object& object) -> std::optional<const requirements::CityView*> {
            if (object == params.subject) return &requirement_city;
            return {};
        }, &context.rules};
    requirements::CityHasXPopulation two_citizens(queries, 2 * 256);
    requirements::CityHasFullLoyalty full_loyalty(queries);
    check(two_citizens.Initialize(params) && !two_citizens.IsMet() &&
          full_loyalty.Initialize(params) && full_loyalty.IsMet(), "starting city requirements");
    population.signal = [&](const City& changed, int delta) {
        check(&changed == &city && !owner.trace.empty() && owner.trace.back() == "religion", "religion before population signal");
        signals.population.Emit(&requirement_city, delta);
    };
    governors::Site site{owner.id, loyalty, &rates};
    governors::Rules appointments;
    appointments.base_turns = 2;
    appointments.governors = {{.hash = 3212767829u, .name = "Pingala", .promotions = {0}}};
    appointments.promotions = {{.base = true}};
    appointments.modifiers = {{0, governors::AdjustCityYieldModifier{{types.science}, {15}}},
                              {0, governors::AdjustCityYieldModifier{{types.culture}, {15}}}};
    governors::Governors governors{players[0], context, appointments, {&site, 1}};
    auto science_bonus = std::make_shared<modifiers::SimpleModifierDefinition>();
    auto culture_bonus = std::make_shared<modifiers::SimpleModifierDefinition>();
    science_bonus->id = "LIBRARIAN_SCIENCE_YIELD_BONUS";
    culture_bonus->id = "LIBRARIAN_CULTURE_YIELD_BONUS";
    governors::GovernorEffects bonuses(governors, {science_bonus, culture_bonus});
    upkeep.governors = &governors;
    governors.ChangeGovernorPoints(1);
    check(governors.AppointGovernor(0), "appoint educator");
    governors.AssignGovernor(0, site.key());
    context.amenities = [&](const auto&) { return state.ResolveGrowth(inputs).amenities; };
    context.food_yield_q8 = [&](const auto&) { return rates.GetYield(types.food); };
    context.signal = [&](const auto& changed) {
        check(state.culture.next_plot == 503 && rng.calls == (first ? 1u : 2u), "culture before identity");
        check(&changed.city == &city && city.population == 2, "loyalty reads the new population");
        check(two_citizens.IsMet(), "population requirement updated before loyalty");
        signals.loyalty.Emit(requirement_city);
        owner.trace.push_back("identity");
    };
    inputs.identity.emplace(loyalty, context, owner.record);
    constexpr std::uint32_t ids[] = {5};
    DistrictCombat district{200};
    inputs.defenses = {.urban_defenses = 400, .max_ranged_strength_trained = 10, .districts = ids};
    inputs.defenses.find_district = [&](auto id) {
        check(id == 5 && state.GetProjectProduction() && state.ResolveGrowth(inputs).food_yield_q8 == 1792,
              "combat sees citizen assignment and old project flag");
        owner.trace.push_back("combat");
        return &district;
    };
    inputs.power.signal = [&](bool powered) {
        check(!powered && !state.GetProjectProduction() && district.attacks_remaining == 1,
              "power after combat and project reset");
        owner.trace.push_back("power");
    };

    turn.DoTurnActivate(false);
    check(scoring.cached_turn == -1 && owner.trace.empty() && queue.GetCurrentBuildProgress() == 16639 && city.population == 1,
          "repeat player activation leaves city unchanged");
    CityGame game{turn};
    CityBuildQueue* queues[]{&queue};
    PlayerCities owned_queues{game.turns.players[0], queues};
    turn.completion_cities = &owned_queues;
    game.activate(1);
    check(owner.trace == std::vector<std::string_view>{
              "religion", "culture", "identity", "citizens", "combat", "power"},
          "first activation order");
    check(rates.project == 0xffffffffu && !rates.effects[types.food].project_q8 &&
          rates.GetProductionYield() == 1280, "project yield reset and second worker production");
    check(scoring.cached_turn == 1 && scoring.cached_score == 7 && scoring.GetScore(2) == 9,
          "activation score precedes the new building and population");
    check(techs.overflow_q8 == 640 && civics.overflow_q8 == 332,
          "Palace plus one citizen contributes to player science and culture");
    check(points.GetPointsEarnedThisTurn(0) == 256 && events.balances == std::vector<int>{128} &&
          world_faith.players[0].faith_q8 == 128,
          "faith credited once before first population change");
    check(events.reports == 1 && belief.entries == religion::List{{-1, 2, 25600, 0, true}} &&
          belief.turns == -1 && treasury.GetGoldBalance() == 4352,
          "first activation pressure, followers and tax");
    check(queue.entries.empty() && queue.GetConstructionPlot(granary) == -1 &&
          buildings.GetBuildingLocation(granary) == center && buildings.GetEraCreated(granary) == 0 &&
          stats.GetNumBuildingsBuilt(granary) == 1 && rng.seed == 0x41c67ea6, "Granary completion");
    const auto* educator = governors.GetAssignedGovernor(site);
    check(educator && educator->GetTurnsOnSite(site.key()) == 1 && !educator->established &&
          loyalty.assigned_governor_pressure == 8 && !rates.effects[types.science].modifier_percent,
          "assignment gives pressure before establishment");
    check(loyalty.GetLoyalty() == 25600 && loyalty.GetTransferPlayer() == -1,
          "unopposed city remains fully loyal");
    first = false;
    loyalty.per_turn_q8 = -150 * 256;
    owner.trace.clear();
    state.SetProjectProduction(true);
    district.attacks_remaining = 0;
    const int centers[]{center};
    work.district_plots = centers;
    inputs.production = {.cost = 60, .type_hash = 0x874bf3a0u, .prerequisite_district = 0};
    std::array<BuildingDefinition, 4> catalogue{};
    catalogue[monument] = {.rules = inputs.production, .completion = &completion};
    BuildingProduction construction{catalogue};
    queue.effects.buildings = &construction;
    CityOperationManager operations{game.turns, 0};
    city_operations::Codec codec{operations, map, {hashes}};
    city_operations::Cache cache{operations, map, queue};
    cache.player.active = game.turns.players[0].IsTurnActive();
    cache.find = [&](auto id) { return id == owner.id ? &queue : nullptr; };
    cache.broadcast = [&](const auto& packet) { game.context.BroadcastMessage(packet, codec); };
    int refreshes = 0;
    cache.update_blocking = [&](int id) {
        ++refreshes;
        game.turns.UpdateEndTurnBlockingState(id, game);
    };
    game.queue.BindCityOperations(codec, cache);
    city_operations::RequestCityOperation(cache, 0, owner.id, CityBuildOperation::hash,
                                          {{0xb5361112, inputs.production.type_hash}});
    game.context.RequestAction(messages::action::end_turn, -1);
    check(queue.entries.empty() && game.context.HasPendingMessages() && !refreshes,
          "construction and completion requests are deferred");
    game.context.ProcessMessages();
    check(queue.Front() && queue.Front()->item.index == monument && queue.overflow_q8 == 1023 &&
          refreshes == 1 && game.completions == 1 && game.turns.IsNewTurn() &&
          !game.context.HasPendingMessages(), "production order preserves overflow through end turn");
    std::stringstream next_save;
    stream.Write(next_save, queue);
    queue.Reset({4, 0, 0, 0, 0});
    stream.Read(next_save, queue);
    check(queue.effects.buildings == &construction && queue.Front()->GetBuildingType() == monument &&
          queue.GetConstructionPlot(monument) == center && queue.overflow_q8 == 1023 &&
          queue.GetCurrentBuildProgress() == 0 && !queue.pending_front && rng.calls == 1,
          "restore external order and carry in the live city before second activation");
    game.activate(2);
    check(owner.trace == std::vector<std::string_view>{
              "culture", "identity", "citizens", "combat", "power", "transfer"},
          "second activation and transfer order");
    check(!full_loyalty.IsMet() && loyalty.GetLoyalty() == 0 && loyalty.GetTransferPlayer() == 2 &&
          owner.record.transfer_player == 2 && rates.loyalty_q8 == 0,
          "loyalty selects Free Cities and updates yield context before transfer");
    const auto governor_owner = bonuses.Find(*educator);
    check(governor_owner && governor_owner->GetOwnedModifiers() == std::vector<int>{1,2} &&
          bonuses.system.GetModifiersAffecting(governor_owner).size() == 2, "two active Librarian modifiers");
    check(educator->established && rates.effects[types.science].modifier_percent == 15 &&
          rates.effects[types.culture].modifier_percent == 15,
          "establishment applies both bonuses after collecting this round's yields");
    check(scoring.cached_turn == 2 && scoring.cached_score == 9,
          "next activation scores both gains");
    check(techs.overflow_q8 == 1408 && civics.overflow_q8 == 741,
          "next activation collects two citizens and the Palace");
    check(events.balances == std::vector<int>{128, 512} && world_faith.players[0].faith_q8 == 512 &&
          points.GetPointsTotal(0) == 512,
          "unused points increase faith only on the next activation");
    check(events.reports == 1 && belief.entries[0].pressure == 25600 &&
          treasury.GetGoldBalance() == 6144 && treasury.GetLastIncome() == 1792,
          "second activation must collect tax without repeating population effects");
    check(queue.GetCurrentBuildProgress() == 2303 && !buildings.HasBuilding(monument) &&
          queue.GetConstructionPlot(monument) == center && rng.seed == 0x967eb0e7,
          "overflow consumed once by supplied Monument order");
    governors.OnGovernorRemovedFromCity(*governors.EditGovernor(0), site);
    check(!rates.effects[types.science].modifier_percent && !rates.effects[types.culture].modifier_percent &&
          bonuses.system.GetAllModifiers().empty(), "removal reverses both Librarian bonuses");
}

void test_growth_activation() {
    Map map(8, 6, false, false);
    Random rng;
    BorderExpansion border{map, rng};
    City city{1, 0};
    CityCitizens citizens;
    CityBuildQueue queue;
    CityBuildings buildings;
    BuildingCompletion completion{buildings, 0};
    CityTurnState state{city, queue, citizens};
    CityTurnManager manager{&state};
    initialization::Configuration config;
    config.eras = {{0x3000, 0}};
    config.start_eras = {{0x3000, -4000}};
    config.start_era = 0x3000;
    const int rates[] = {50};
    GrowthRates growth_rates{config, rates};
    const ProjectAmenities projects[] = {{.while_active = 3}};
    CityTurnInputs inputs{completion, border, [] {}, [] {}};
    inputs.growth.amenities.projects = projects;
    queue.entries.push_back({{ProductionKind::project, 0}});
    check(state.ResolveGrowth(inputs).amenities == 3, "active queue supplies project amenities");
    queue.entries.clear();
    inputs.start_era_rates = &growth_rates;
    inputs.growth.food.other_base_q8 = 3 * 256;
    inputs.growth.amenities.civics = 1;
    inputs.growth_turn = {.turn = 31, .city = {2, 19}};
    std::vector<GrowthNotification> notices;
    inputs.growth_turn.notify = [&](WorkerCityID id, GrowthNotification type) {
        check(id == WorkerCityID{2, 19}, "city growth notification routed by activation");
        notices.push_back(type);
        if (type == GrowthNotification::housing) inputs.growth.amenities.civics = 0;
    };
    manager.DoTurnActivate(inputs);
    check(city.growth.GetFood() == 192 && city.growth.last_low_amenities == 31 &&
          notices == std::vector{GrowthNotification::housing, GrowthNotification::low_amenities} &&
          !rng.calls, "activation applies era rate, then refreshes amenities after a housing event");
}

void test_activation_guards() {
    Map map(8, 6, false, false);
    Random rng;
    BorderExpansion border{map, rng};
    City city{1, 15};
    CityCitizens citizens;
    CityBuildQueue queue;
    queue.salvage_q8 = 17;
    queue.entries.push_back({{ProductionKind::building, 0}});
    queue.buildings_q8.resize(1);
    CityBuildings buildings;
    buildings.entries.resize(1);
    BuildingCompletion completion{buildings, 3};
    CityTurnInputs inputs{completion, border, {}, {}};
    CityTurnManager manager;
    manager.DoTurnActivate(inputs);
    CityTurnState state{city, queue, citizens};
    manager.state = &state;
    const auto reject = [&] {
        try {
            manager.DoTurnActivate(inputs);
            throw std::runtime_error("invalid city input accepted");
        } catch (const std::invalid_argument&) {
            check(queue.salvage_q8 == 17 && queue.GetCurrentBuildProgress() == 0 &&
                  city.growth.GetFood() == 15 && rng.calls == 0, "rejected order changed state");
        }
    };
    reject();
    constexpr std::int32_t powered[] = {2};
    GrowthBuilding row{.food = {.powered_changes = powered, .per_era = 1}};
    inputs.growth.buildings = {&row, 1};
    CityCitizens other_citizens;
    PopulationEffects other{other_citizens};
    inputs.population = &other;
    reject();
    inputs.population = nullptr;
    plot_yield::Definitions defs{{0, 1, 2, 3, 4, 5}};
    plot_yield::Rules rules{map, defs};
    plot_yield::CityState plots{{0, 3}, 0, &buildings};
    CityYields mismatched{city, other_citizens, queue, rules, plots};
    mismatched.buildings.resize(1);
    inputs.yields = &mismatched;
    reject();
    inputs.yields = nullptr;
    identity::CulturalIdentity local_identity{city, 0, map.GetPlotXY(0)};
    const identity::Player players[]{{.id = 0}};
    const identity::Context world{.map = &map, .alive = players};
    ActivationCity wrong{1, -1};
    inputs.identity.emplace(local_identity, world, wrong);
    reject();
    inputs.identity.reset();
    inputs.production.wonder = true;
    reject();

    buildings.SetBuildingLocation(0, 0);
    buildings.SetEraCreatedToGameEra(0, 1);
    inputs.loyalty_q8 = 10;
    inputs.city_modifier_q8 = 11;
    inputs.start_era_growth_percent = 12;
    auto growth = state.ResolveGrowth(inputs);
    check(growth.food_yield_q8 == 1024 && growth.loyalty_q8 == 10 && growth.city_modifier_q8 == 11 &&
          growth.start_era_growth_percent == 12, "era, powered rows and growth modifiers");
    state.power.required_q8 = 1;
    check(state.ResolveGrowth(inputs).food_yield_q8 == 512, "stored power before recalculation");
    buildings.entries[0].pillaged = true;
    check(state.ResolveGrowth(inputs).food_yield_q8 == 0, "pillaged food");

    // A direct activation with no front order still runs growth and power.
    buildings.entries[0].pillaged = false;
    inputs.production = {};
    queue.entries.clear();
    inputs.base_q8 = 5;
    bool identity = false;
    inputs.activate_identity = [&] { identity = true; };
    inputs.assign_citizens = [&] { check(identity, "identity before assignment"); };
    manager.DoTurnActivate(inputs);
    check(queue.overflow_q8 == 22 && !queue.salvage_q8 && city.growth.GetFood() == 15 &&
          state.power.GetRequiredPower() == 0 && state.ResolveGrowth(inputs).food_yield_q8 == 1024,
          "activation applies salvage, grows with old power, then refreshes demand");
}

}  // namespace

int main() {
    try {
        test_buyable_plots();
        test_border_queries();
        test_borders();
        test_defenses();
        test_power_construction();
        test_power_sources();
        test_power_activation();
        test_granary();
        test_growth_activation();
        test_activation_guards();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::City::Combat
// XP2 test 0x28adcb0
void test_0x28adcb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28adcb0";
}
// XP2 test 0x28ae750
void test_0x28ae750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28ae750";
}
// XP2 test 0x28ae770
void test_0x28ae770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28ae770";
}
// XP2 test 0x2872030
void test_0x2872030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2872030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Culture
// XP2 test 0x2882430
void test_0x2882430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2882430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::FreePowerSource
// XP2 test 0x28b6f50
void test_0x28b6f50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28b6f50";
}
// XP2 test 0x28b7070
void test_0x28b7070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28b7070";
}
// XP2 test 0x28c0bd0
void test_0x28c0bd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28c0bd0";
}
// XP2 test 0x28c0c20
void test_0x28c0c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28c0c20";
}
// XP2 test 0x28c0500
void test_0x28c0500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28c0500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::GeneratedPowerSource
// XP2 test 0x28c0660
void test_0x28c0660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28c0660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Power
// XP2 test 0x28b68f0
void test_0x28b68f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28b68f0";
}
// XP2 test 0x28be660
void test_0x28be660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28be660";
}
// XP2 test 0x28bed00
void test_0x28bed00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28bed00";
}
// XP2 test 0x271d3a0
void test_0x271d3a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271d3a0";
}
// XP2 test 0x271d440
void test_0x271d440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271d440";
}
// XP2 test 0x271d4e0
void test_0x271d4e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271d4e0";
}
// XP2 test 0x271d570
void test_0x271d570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271d570";
}
// XP2 test 0x28bf750
void test_0x28bf750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28bf750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::RequiredPowerSource
// XP2 test 0x28b7570
void test_0x28b7570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28b7570";
}
// XP2 test 0x28b7690
void test_0x28b7690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28b7690";
}
// XP2 test 0x28c15d0
void test_0x28c15d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28c15d0";
}
// XP2 test 0x28c1760
void test_0x28c1760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28c1760";
}
// XP2 test 0x28c15f0
void test_0x28c15f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28c15f0";
}
// XP2 test 0x28c0600
void test_0x28c0600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28c0600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::TemporaryPowerSource
// XP2 test 0x28b7250
void test_0x28b7250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28b7250";
}
// XP2 test 0x28b7380
void test_0x28b7380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28b7380";
}
// XP2 test 0x28c10a0
void test_0x28c10a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28c10a0";
}
// XP2 test 0x28c1240
void test_0x28c1240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28c1240";
}
// XP2 test 0x28c0570
void test_0x28c0570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28c0570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::TurnManager
// XP2 test 0x28c8f10
void test_0x28c8f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28c8f10";
}
// XP2 test 0x28c8f20
void test_0x28c8f20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28c8f20";
}
// XP2 test 0x28c8fe0
void test_0x28c8fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28c8fe0";
}
// XP2 test 0x28c8ff0
void test_0x28c8ff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28c8ff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::District::Combat
// XP2 test 0x2921270
void test_0x2921270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2921270";
}
// XP2 test 0x2921280
void test_0x2921280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2921280";
}
#endif // XP2 scaffold
