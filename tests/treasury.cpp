#include "c6/treasury.hpp"
#include "c6/climate.hpp"
#include "c6/score.hpp"
#include "c6/stats.hpp"
#include "c6/unit_lifetime.hpp"
#include "construction_fixture.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {

constexpr std::int32_t gold = 256;
using Limits = std::numeric_limits<std::int32_t>;

void Check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void CheckBalance() {
    c6::Treasury treasury{0};
    Check(treasury.GetGoldBalance() == 0, "initial balance");
    treasury.SetGoldBalance(257);
    treasury.ChangeGoldBalance(-258);
    Check(treasury.GetGoldBalance() == -1, "balance can be negative outside taxation");
    treasury.ChangeGoldBalance(Limits::min());
    Check(treasury.GetGoldBalance() == Limits::min(), "debit saturates");
    treasury.MultiplyGoldBalance(100 * gold);
    Check(treasury.GetGoldBalance() == Limits::min(), "negative product saturates");
    treasury.SetGoldBalance(Limits::max() - 1);
    treasury.ChangeGoldBalance(2);
    Check(treasury.GetGoldBalance() == Limits::max(), "credit saturates");
    treasury.MultiplyGoldBalance(1);
    Check(treasury.GetGoldBalance() == Limits::max(), "positive product saturates");
    treasury.SetGoldBalance(-257);
    treasury.MultiplyGoldBalance(-50 * gold);
    Check(treasury.GetGoldBalance() == -128, "percentage is added to 100 before division");
    treasury.MultiplyGoldBalance(25 * gold);
    Check(treasury.GetGoldBalance() == -160, "positive percentage increase");
    treasury.MultiplyGoldBalance(-100 * gold);
    Check(treasury.GetGoldBalance() == 0, "remove entire balance");
    std::vector<int> events;
    treasury.gold_report = [&](int player) {
        Check(!player, "balance report owner");
        events.push_back(treasury.GetGoldBalance());
    };
    treasury.gold_signal = [&](int player, int whole) {
        Check(!player, "balance signal owner");
        events.push_back(whole);
    };
    treasury.SetGoldBalance(257);
    treasury.SetGoldBalance(257);
    treasury.ChangeGoldBalance(0);
    treasury.ChangeGoldBalance(-258);
    treasury.gold_signal = {};
    treasury.SetGoldBalance(1);
    Check(events == std::vector<int>{257, 1, -1, -1, 1}, "change-only report precedes signed whole signal");
}

void CheckLifecycle() {
    c6::Treasury t{3};
    Check(t.GetPlayer() == 3 && t.archive_id == UINT32_MAX, "construction binds owner");
    t.Initialize(7, true);
    Check(t.GetPlayer() == 7 && t.archive_id == 0x240007, "participant treasury component");
    c6::TreasuryInputs inputs{};
    inputs.deal_items[{4, 1}] = {0, 7, 2};
    t.ChangeGoldDiplomaticDeal({4, 1}, true, inputs);
    t.ChangeGoldDispersalForImprovement(3, 17);
    t.SetGoldBalance(-15 * gold);
    t.SetGoldRateChange(13);
    t.ChangeGoldInterestPercent(50);
    t.SetMaintDiscountPerUnit(Limits::max());
    t.ChangeMaintDiscountPerUnit(1);
    t.ChangeMaintDiscountPerWMDModifier(-30);
    t.SetUnitUpgradeDiscountPercent(30);
    t.ChangeUnitUpgradeDiscountPercent(-35);
    t.SetLeviedUnitUpgradeDiscountPercent(-7);
    t.ChangeLeviedUnitUpgradeDiscountPercent(180);
    Check(t.GetMaintDiscountPerUnit() == Limits::min() && t.GetMaintDiscountPerWMDModifier() == -30 &&
          t.GetUnitUpgradeDiscountPercent() == -5 && t.GetLeviedUnitUpgradeDiscountPercent() == 173 &&
          t.GetGoldDispersalForImprovmenet(3) == 17, "independent signed discount counters");
    Check(t.DoTaxForGold(inputs) == 1 && t.GetBankruptcyAmenities() == 2 &&
          t.GetLastIncome() && t.GetLastIncomeExcludingTrade(), "populate caches before reset");
    t.SetGoldBalance(7);
    int reports = 0;
    t.gold_report = [&](int) { ++reports; };
    t.Reset();
    Check(t.GetGoldBalance() == 0 && !t.GetGoldRateChange() && !t.GetGoldInterestPercent() &&
          !t.GetLastIncome() && !t.GetLastIncomeExcludingTrade() && !t.GetBankruptcyAmenities() &&
          !t.GetUnitUpgradeDiscountPercent() && !t.GetLeviedUnitUpgradeDiscountPercent() &&
          !t.GetMaintDiscountPerUnit() && !t.GetMaintDiscountPerWMDModifier() &&
          !t.GetGoldDispersalForImprovmenet(3) && !t.GetGoldYield(inputs) &&
          t.archive_id == 0x240007 && !reports, "silent reset keeps archive ID and removes deal keys");
    t.SetGoldRateChange(42);
    t.ChangeGoldDispersalForImprovement(3, 9);
    t.ChangeGoldDiplomaticDeal({4, 1}, true, inputs);
    t.Uninitialize();
    Check(t.archive_id == UINT32_MAX && !t.GetGoldDispersalForImprovmenet(3) &&
          t.GetGoldYield(inputs) == 42 && t.GetLastIncomeExcludingTrade() == 42 &&
          reports == 1 && t.GetPlayer() == 7, "uninitialize only clears collections and archive ID");
    t.Initialize(2, false);
    Check(t.archive_id == UINT32_MAX && t.GetPlayer() == 2 && !t.GetGoldRateChange() && reports == 1,
          "nonparticipant also resets");
}

void CheckRateEvents() {
    c6::Treasury t{4};
    t.SetGoldBalance(-257);
    std::vector<int> events;
    t.gold_report = [&](int player) {
        Check(player == 4, "rate report owner");
        events.push_back(t.GetGoldRateChange());
    };
    t.gold_signal = [&](int player, int balance) {
        Check(player == 4, "rate signal owner");
        events.push_back(balance);
    };
    t.SetGoldRateChange(257);
    t.SetGoldRateChange(257);
    t.ChangeGoldRateChange(0);
    t.ChangeGoldRateChange(-1);
    t.gold_signal = {};
    t.SetGoldRateChange(Limits::max());
    t.ChangeGoldRateChange(1);
    Check(events == std::vector<int>{257, -2, 256, -2, Limits::max(), Limits::min()},
          "changed rate reports precede signals carrying whole balance");
}

void CheckEffects() {
    c6::Treasury t{0};
    t.SetGoldBalance(100 * gold);
    c6::AdjustMultiplyTreasury multiply;
    Check(multiply.Initialize(-1) && !multiply.Apply(t) && !multiply.SupportsRemove() &&
          !multiply.Remove(t) && t.GetGoldBalance() == 99 * gold,
          "multiply floors the percent, mutates once and returns false");
    Check(multiply.Initialize(std::nullopt) && !multiply.Apply(t) && t.GetGoldBalance() == 99 * gold,
          "missing amount resets multiplier");
    c6::AdjustPlayerGoldInterestPercent interest;
    Check(interest.Initialize(640) && interest.Apply(t) && t.GetGoldInterestPercent() == 640 &&
          t.GetGoldYield({}) == 633 && interest.Remove(t) && !t.GetGoldInterestPercent(),
          "interest keeps fractions and removes the same percentage");
    c6::AdjustGoldDispersal dispersal;
    Check(dispersal.Initialize(-1, gold) && dispersal.Apply(t) && dispersal.Remove(t) &&
          t.dispersal_gold_q8.empty(), "missing improvement skips both changes");
    Check(dispersal.Initialize(3, gold + 255) && dispersal.Apply(t) &&
          t.GetGoldDispersalForImprovmenet(3) == gold && dispersal.Remove(t) &&
          !t.GetGoldDispersalForImprovmenet(3), "dispersal adds whole gold to one improvement");
    c6::AdjustUnitMaintenanceDiscount units;
    c6::AdjustWMDMaintenanceModifier wmd;
    c6::AdjustPlayerUnitUpgradeDiscountPercent upgrade;
    c6::AdjustPlayerLeviedUnitUpgradeDiscountPercent levy;
    Check(units.Initialize(257) && units.Apply(t) && t.GetMaintDiscountPerUnit() == 1 &&
          wmd.Initialize(33 * gold + 7) && wmd.Apply(t) && t.GetMaintDiscountPerWMDModifier() == 33 &&
          upgrade.Initialize(-257) && upgrade.Apply(t) && t.GetUnitUpgradeDiscountPercent() == -2 &&
          levy.Initialize(99 * gold + 1) && levy.Apply(t) && t.GetLeviedUnitUpgradeDiscountPercent() == 99,
          "whole upkeep and upgrade effects use separate counters");
    Check(units.Remove(t) && wmd.Remove(t) && upgrade.Remove(t) && levy.Remove(t) &&
          !t.GetMaintDiscountPerUnit() && !t.GetMaintDiscountPerWMDModifier() &&
          !t.GetUnitUpgradeDiscountPercent() && !t.GetLeviedUnitUpgradeDiscountPercent(),
          "removal negates the original whole amount");
}

void CheckCityQuote() {
    c6::Treasury treasury{0};
    Check(!treasury.CanAfford(120), "unfunded Scout quote");
    treasury.SetGoldBalance(256000);
    Check(treasury.CanAfford(120), "funded Scout quote");
    treasury.ChangeGoldBalance(-120 * gold);
    Check(treasury.GetGoldBalance() == 225280 && treasury.GetLastIncome() == 0
        && treasury.GetLastIncomeExcludingTrade() == 0, "archived purchase debit");
    Check(!treasury.CanAfford(std::nullopt), "missing city");
    treasury.SetGoldBalance(120 * gold - 1);
    Check(!treasury.CanAfford(120), "fraction short of quote");
    treasury.ChangeGoldBalance(1);
    Check(treasury.CanAfford(120), "exact quote");
    treasury.SetGoldBalance(-1);
    Check(!treasury.CanAfford(0) && treasury.CanAfford(-1), "signed whole balance comparison");
}

void CheckYield() {
    c6::Treasury treasury{4};
    treasury.ChangeGoldInterestPercent(-1);
    Check(treasury.GetGoldInterestPercent() == 0, "interest cannot become negative");
    treasury.ChangeGoldInterestPercent(640);
    treasury.SetGoldBalance(337);
    Check(treasury.GetGoldYield({}) == 8, "fractional percent interest");
    treasury.SetGoldRateChange(1);
    treasury.ChangeGoldRateChange(-3);
    Check(treasury.GetGoldRateChange() == -2, "rate change preserves sign and fraction");

    c6::CityGold cities[]{{257}, {384}};
    c6::TreasuryInputs inputs{.cities = cities, .beliefs_q8 = 3, .tokens_q8 = 4,
        .tributaries_q8 = 5, .delegations = 1, .embassies = 2, .monopolies = 3,
        .tributaries_percent_q8 = 10 * gold, .great_people_percent_q8 = 15 * gold};
    Check(treasury.GetGoldYield(inputs) == 2743, "apply combined percent once to full base");
    cities[0].park_tourism = 3;
    cities[1].park_tourism = 4;
    inputs.park_gold_per_tourism = 2;
    auto tracked = treasury.CalculateGoldYield(inputs);
    Check(tracked.base.Value() == 2195 + 14 * gold && tracked.modifier.Value() == 25 * gold &&
          tracked.Value() == 2743 + 14 * 320, "park income enters base before modifiers");
    inputs.park_gold_per_tourism = -1;
    Check(treasury.CalculateGoldYield(inputs).Value() == 2743, "nonpositive park rate ignored");
    inputs.in_anarchy = true;
    Check(treasury.GetGoldYield(inputs) == 0, "anarchy skips all yield sources");

    treasury.SetGoldRateChange(0);
    treasury.SetGoldBalance(50000 * gold);
    Check(treasury.GetGoldYield({}) == 1000 * gold, "interest cap");
    treasury.ChangeGoldInterestPercent(-640);
    treasury.SetGoldRateChange(257);
    Check(treasury.GetGoldYield({.monopolies = -2, .great_people_percent_q8 = -50 * gold}) == 129,
        "negative percentage truncates toward zero before addition");
    treasury.SetGoldRateChange(Limits::max());
    Check(treasury.GetGoldYield({.tokens_q8 = 1}) == Limits::min(), "yield addition wraps");
}

void CheckDeals() {
    c6::Treasury treasury{0};
    c6::CityGold cities[]{{4 * gold}};
    c6::TreasuryInputs inputs{.cities = cities, .great_people_percent_q8 = 50 * gold};
    inputs.deal_items[{2, 1}] = {1, 0, 3};
    inputs.deal_items[{2, 2}] = {0, 1, 2};
    inputs.deal_items[{2, 3}] = {1, 2, 99};
    treasury.ChangeGoldDiplomaticDeal({2, 1}, true, inputs);
    treasury.ChangeGoldDiplomaticDeal({2, 2}, true, inputs);
    treasury.ChangeGoldDiplomaticDeal({2, 3}, true, inputs);
    treasury.ChangeGoldDiplomaticDeal({9, 1}, true, inputs);
    Check(treasury.GetGoldYield(inputs) == 2688, "only active incoming deals enter gross yield");
    Check(treasury.GetTotalMaintenance(inputs) == 512, "only active outgoing deals cost gold");
    Check(treasury.GetLastIncomeExcludingTrade() == 2432, "reverse whole payments after modifiers");
    Check(treasury.GetLastIncome() == 0, "editing deals leaves net income unchanged");
    treasury.ChangeGoldDiplomaticDeal({2, 1}, true, inputs);
    Check(treasury.GetLastIncomeExcludingTrade() == 11 * gold, "duplicate payments count twice");
    treasury.ChangeGoldDiplomaticDeal({2, 1}, false, inputs);
    Check(treasury.GetLastIncomeExcludingTrade() == 8 * gold, "removal erases every matching pair");
    inputs.in_anarchy = true;
    Check(treasury.CalculateGoldYieldExcludingTrade(inputs) == 2 * gold,
        "reversal still runs after anarchy zeroes gross yield");
    inputs.deal_items.clear();
    treasury.ChangeGoldDiplomaticDeal({5, 5}, false, inputs);
    Check(treasury.GetLastIncomeExcludingTrade() == 0, "unmatched removal refreshes cached result");
}

void CheckMaintenance() {
    c6::Treasury treasury{3};
    const std::int32_t buildings[]{1, 0, 3};
    const c6::DistrictUpkeep districts[]{{5, false, false}, {6, true, true}, {2, true, false}};
    c6::CityGold cities[]{{0, 0, buildings, districts}, {0, 0, buildings}};
    const c6::UnitUpkeep units[]{{3, 2, 1, 1}, {1, 12, 3, 1}, {0, 7, 7, 7}};
    const c6::WmdUpkeep wmds[]{{5, 2}, {-1, 1}};
    treasury.maintenance_discount_per_unit = 1;
    Check(treasury.CalculateMaintenanceFromCities(cities) == 10 * gold,
        "only present districts with an unpillaged copy cost gold");
    Check(treasury.CalculateUnitMaintenance(units) == 17 * gold,
        "formation costs round halves up before applying the flat discount");
    Check(treasury.CalculateWMDMaintenance(wmds) == 10 * gold, "default full cost");
    treasury.wmd_maintenance_modifier = 33;
    Check(treasury.CalculateWMDMaintenance(wmds) == 840, "truncate percentage factor before cost");
    Check(treasury.GetTotalMaintenance({.cities = cities, .units = units, .wmds = wmds})
        == 27 * gold + 840, "aggregate upkeep retains fractions");
}

void CheckAccounting() {
    using Source = c6::MaintenanceStep::Source;
    c6::Treasury t{3};
    c6::MaintenanceSteps steps;
    const int costs[]{2, 1};
    c6::CityGold cities[]{{}, {.building_costs = costs}};
    const c6::UnitUpkeep units[]{{3, 2, 1, 1}, {1, 1, 0, 1}, {0, 1, 1, 1}};
    const c6::WmdUpkeep wmds[]{{1, 0}, {5, 2}, {-1, 8}};
    t.SetMaintDiscountPerUnit(1);
    t.ChangeMaintDiscountPerWMDModifier(33);
    Check(t.CalculateMaintenanceFromCities(cities, &steps) == 3 * gold &&
          steps == c6::MaintenanceSteps{{Source::city, 3 * gold, 1}}, "skip zero city subtotal");
    Check(t.CalculateUnitMaintenance(units, &steps) == 14 * gold &&
          steps == c6::MaintenanceSteps{{Source::unit, 4 * gold, 0, 3, 1, 2, 0},
                                        {Source::unit, 4 * gold, 0, 5, 1, 1, 1},
                                        {Source::unit, 5 * gold, 0, 6, 1, 1, 2},
                                        {Source::unit, gold, 1, 2, 1, 1, 2}},
          "definition then formation order, discounted singles and zero counts omitted");
    Check(t.CalculateWMDMaintenance(wmds, &steps) == 840 && t.GetWMDMaintenance(wmds) == 3 &&
          steps == c6::MaintenanceSteps{{Source::wmd, 840, 1}}, "whole query floors fractional upkeep");
    c6::TreasuryInputs inputs{.cities = cities, .units = units, .wmds = wmds, .current_turn = 15};
    inputs.deal_items[{5, 1}] = {3, 1, 2, 10, 6};
    inputs.deal_items[{5, 2}] = {1, 3, 9, 20, 5};
    inputs.deal_items[{4, 7}] = {3, 2, 1, 4, 9};
    for (auto key : {c6::GoldDealKey{5, 1}, {5, 2}, {4, 7}, {99, 2}, {5, 1}})
        t.ChangeGoldDiplomaticDeal(key, true, inputs);
    auto total = t.CalculateTotalMaintenance(inputs, &steps);
    Check(total.Value() == 22 * gold + 840 && total.modifier.Value() == 0 &&
          t.GetTotalMaintenance(inputs) == total.Value() && steps.size() == 4 &&
          steps[0] == c6::MaintenanceStep{Source::cities, 3 * gold} &&
          steps[1] == c6::MaintenanceStep{Source::units, 14 * gold} &&
          steps[2] == c6::MaintenanceStep{Source::wmds, 840} &&
          steps[3].source == Source::deals && steps[3].amount_q8 == 5 * gold,
          "only outgoing deals have nested steps in aggregate");
    const auto& items = steps[3].details;
    Check(items.size() == 3 && items[0] == items[2] && items[0].deal == c6::GoldDealKey{5, 1} &&
          items[0].amount_q8 == 2 * gold && items[0].index == 1 && items[0].turns_left == 1 &&
          items[1].deal == c6::GoldDealKey{4, 7} && items[1].index == 2 && items[1].turns_left == -2,
          "preserve key order, duplicates and signed remaining turns");
    Check(!t.CalculateTotalMaintenance({}, &steps).Value() && steps.empty(), "no matching items");
}

void CheckLiveMaintenance() {
    using Source = c6::MaintenanceStep::Source;
    c6::test::ConstructionFixture f;
    c6::ResourceClimate resources;
    c6::climate::Manager climate{resources};
    climate.map = &f.yields;
    climate.lowlands = {{1, f.p->index}};
    climate.last_severity = 2;
    c6::Treasury t{0};
    c6::MaintenanceSteps steps;
    const c6::BuildingUpkeep buildings[]{{4, 1, 0}, {99, 2, 3}, {-1}, {7}};
    f.city.buildings.entries = {{2, -1, true}, {3}, {4}, {-1}};
    c6::plot_yield::DistrictState d0{0, false}, d1{1, true, true}, d2{1, true};
    c6::DistrictWork a{d0, 5}, b{d1, 6}, c{d2, 7};
    c6::PlayerDistrictProduction owner{};
    c6::DistrictProduction live{owner, f.yields, {&a, &b, &c}};
    const c6::DistrictUpkeep districts[]{{10, true, false}, {3, false, true}};
    c6::CityGold cities[]{{.districts = districts, .record = &f.city, .buildings = buildings,
                           .climate = &climate, .district_state = &live}};
    Check(!cities[0].GetBuildingMaintenance(-1) && !cities[0].GetBuildingMaintenance(0) &&
          cities[0].GetBuildingMaintenance(1) == 18 && cities[0].GetBuildingMaintenance(2) == -1 &&
          !cities[0].GetBuildingMaintenance(3) && !cities[0].GetBuildingMaintenance(4),
          "live building presence, damage, coastal and ordinary costs");
    Check(t.CalculateMaintenanceFromCities(cities, &steps) == 20 * gold &&
          steps == c6::MaintenanceSteps{{Source::city, 20 * gold, 0}},
          "one fee per complete district type, including a partly pillaged type");
    c6::score::Player score;
    c6::congress::Player congress;
    c6::stats::Stats stats{t, congress};
    const c6::score::CityView views[]{{f.city.city, f.city.buildings}};
    score.cities = views;
    stats.score = &score;
    Check(t.CalculateBuildingMaintenance(buildings, stats, cities, &steps) == 22 * gold &&
          t.GetBuildingMaintenance(buildings, stats, cities) == 22 &&
          steps == c6::MaintenanceSteps{{Source::building, 4 * gold, 0, 4, 0, 1},
                                        {Source::building, 18 * gold, 1, 1, 0, 1}},
          "ordinary building stats count pillaged copies, coastal charges use live climate");
    d2.pillaged = true;
    f.city.buildings.entries[1].pillaged = true;
    Check(t.GetTotalMaintenance({.cities = cities}) == -gold &&
          t.GetBuildingMaintenance(buildings, stats, cities) == 4, "all copies pillaged");
    const int costs[]{5, 2, -1};
    const c6::score::District rows[]{{0, false, false}, {1, true, true}, {1, true, false},
                                      {1, true, false}, {2, true, false}};
    score.districts = rows;
    Check(t.CalculateDistrictMaintenance(costs, score, &steps) == 4 * gold &&
          steps == c6::MaintenanceSteps{{Source::district, 4 * gold, 1, 2, 0, 2}} &&
          t.GetDistrictMaintenance(costs, score) == 4, "district query counts every intact complete copy");
    c6::combat::MeleeUnit corps{}, single{};
    corps.formation = c6::combat::MilitaryFormation::corps;
    const c6::stats::Unit roster[]{{corps, 0, 2}, {single, 0, 2}, {.melee = single, .type = 0,
                                   .domain = 2, .levied = true}};
    stats.units = roster;
    const c6::UnitUpkeep units[]{{3, 8, 0, 0}};
    Check(t.GetUnitMaintenance(units, &stats) == 8, "live counts skip levies and preserve formation");
    single.delayed_death = true;
    Check(t.GetTotalMaintenance({.units = units, .stats = &stats}) == 5 * gold,
          "tax excludes delayed deaths from live counts");
}

void CheckSiphoning() {
    c6::CityGold cities[]{{511, 3}, {4 * gold, 2}, {255, 1}, {9 * gold, -1}};
    Check(c6::Treasury::ApplySiphonLosses(cities) == 3 * gold, "siphoning uses whole yield");
    Check(cities[0].siphoned_gold == 2 && cities[1].siphoned_gold == 0
        && cities[2].siphoned_gold == 1 && cities[3].siphoned_gold == -1, "remaining city losses");
    cities[1].ChangeSiphonedGold(Limits::max());
    cities[1].ChangeSiphonedGold(1);
    Check(cities[1].GetSiphonedGold() == Limits::min(), "siphon counter is signed and wraps");
    c6::CityGold negative[]{{-1, 1}};
    Check(c6::Treasury::ApplySiphonLosses(negative) == -gold && negative[0].siphoned_gold == 2,
        "signed city yield is floored with no lower clamp");
}

void CheckPenalties() {
    c6::Treasury treasury{0};
    treasury.maintenance_discount_per_unit = 1;
    const c6::DisbandCandidate units[]{{1, 1, 0, 0}, {2, 2, 3, 1}, {3, 2, 1, 3},
        {4, 2, 5, 0}, {5, 2, 1, 0}};
    const std::span candidates{units};
    Check(treasury.SelectUnitToDisband(candidates.first(1)) == 0, "discount removes eligibility");
    Check(treasury.SelectUnitToDisband(candidates.first(3)) == 3, "new minimum child count");
    Check(treasury.SelectUnitToDisband(candidates) == 4, "independent promotion minimum, strict ties");

    for (const auto deficit : std::array{1, 9 * gold, 9 * gold + 1, 10 * gold, 19 * gold + 1}) {
        const int attempts = deficit <= 9 * gold ? 0 : (deficit <= 19 * gold ? 1 : 2);
        treasury.SetGoldBalance(-deficit);
        Check(treasury.ApplyBankruptcyPenalties() == attempts, "floor before disband thresholds");
        Check(treasury.GetGoldBalance() == -deficit && treasury.GetBankruptcyAmenities() == 1 + attempts,
            "penalties leave balance negative");
    }
    treasury.SetGoldBalance(0);
    Check(treasury.ApplyBankruptcyPenalties() == 0 && treasury.GetBankruptcyAmenities() == 3,
        "direct penalty call ignores nonnegative balances");
    Check(treasury.DoTaxForGold({}) == 0 && treasury.GetBankruptcyAmenities() == 0,
        "tax clears penalties at exactly zero");
}

void CheckBankruptcyNotices() {
    c6::Treasury t{4};
    t.bankruptcy_rules = {-5, -3, -2, -7};
    std::vector<int> events;
    t.notify = [&](c6::TreasuryNotice notice) {
        Check(notice.player == 4 && notice.type == c6::TreasuryNotice::Type::bankruptcy &&
              !notice.location.IsValid() && t.GetGoldBalance() < 0, "bankruptcy before reset");
        events.push_back(t.GetBankruptcyAmenities());
    };
    const auto attempt = [&] { events.push_back(-1); };
    t.SetGoldBalance(-9 * gold);
    Check(t.ApplyBankruptcyPenalties(attempt) == 2 && events == std::vector<int>{-1, -1, 2},
          "independent intervals, attempts precede owner notification");
    t.SetGoldBalance(-1);
    Check(!t.ApplyBankruptcyPenalties(attempt) && events.back() == 2 && events.size() == 4,
          "above both lines, keep previous amenity penalty and still notify");
    t.bankruptcy_rules.disband_interval = 1;
    t.SetGoldBalance(-8 * gold);
    Check(!t.ApplyBankruptcyPenalties(attempt) && events.size() == 5,
          "negative subsequent quotient skips the disband loop");
    t.SetGoldBalance(0);
    Check(!t.ApplyBankruptcyPenalties(attempt) && events.size() == 5, "nonnegative silent");
}

void CheckDisband() {
    using Type = c6::TreasuryNotice::Type;
    namespace init = c6::initialization;
    c6::test::ConstructionFixture f;
    auto& player = f.grants.State(0);
    auto& t = player.treasury;
    c6::unit_lifetime::Manager manager{f.cities};
    f.grants.types.resize(3);
    f.grants.plot = [](const auto&, const auto&) { return init::PlacementPlot{}; };
    const c6::UnitUpkeep definitions[]{{3, 0, 0, 0}, {1, 0, 0, 0}, {2, 0, 0, 0}};
    std::vector<c6::TreasuryNotice> notices;
    t.notify = [&](const auto& notice) { notices.push_back(notice); };
    t.DisbandUnit(manager, definitions);
    auto* child = manager.Create(0, 1, 3, 4);
    t.SetMaintDiscountPerUnit(1);
    t.DisbandUnit(manager, definitions);
    Check(child && notices.empty() && !child->operations.IsDelayedDeath(),
          "empty and fully discounted rosters have no target");
    auto* parent = manager.Create(0, 0, 4, 5);
    auto* promoted = manager.Create(0, 2, 6, 5);
    Check(parent && promoted, "placed candidates");
    promoted->promotions.insert(7);
    const auto key = c6::unit_lifetime::GetComponentID(*parent);
    manager.pairings.AddChild(key, c6::unit_lifetime::GetComponentID(*child));
    const auto draws = f.gameplay.calls;
    t.DisbandUnit(manager, definitions);
    Check(promoted->operations.IsDelayedDeath() && !parent->operations.IsDelayedDeath() &&
          notices.size() == 1 && notices[0].type == Type::disband && notices[0].unit_type == 2 &&
          notices[0].location == c6::PlotCoord{6, 5} && !promoted->operations.location.IsValid(),
          "fewer children wins, keep location from before delayed death");
    Check(manager.DoDelayedDeath(*promoted), "finish first removal");
    notices.clear();
    t.SetGoldBalance(-20 * gold);
    t.notify = [&](const auto& notice) {
        Check(t.GetGoldBalance() == -20 * gold && t.GetBankruptcyAmenities() == 3 &&
              notice.player == 0 && child->operations.IsDelayedDeath() &&
              parent->operations.IsDelayedDeath() && !manager.pairings.GetNumChildren(key),
              "delayed death detaches child before notice");
        notices.push_back(notice);
    };
    Check(t.DoTaxForGold({.units = definitions, .unit_manager = &manager}) == 2 &&
          notices.size() == 3 && notices[0].type == Type::disband &&
          notices[0].location == c6::PlotCoord{4, 5} && notices[1].type == Type::disband &&
          !notices[1].location.IsValid() && notices[2].type == Type::bankruptcy &&
          !t.GetGoldBalance() && player.units.size() == 2 && draws == f.gameplay.calls,
          "rescans include delayed units before cleanup, bankruptcy last, no draws");
}

void CheckTurn() {
    c6::Treasury treasury{0};
    c6::CityGold cities[]{{3 * gold + 1, 2}};
    c6::TreasuryInputs inputs{.cities = cities};
    treasury.SetGoldBalance(10 * gold);
    treasury.ChangeGoldInterestPercent(10 * gold);
    Check(treasury.DoTaxForGold(inputs) == 0, "normal turn");
    Check(treasury.GetLastIncome() == 2 * gold + 1 && treasury.GetGoldBalance() == 12 * gold + 1,
        "siphon before credit");
    Check(treasury.GetLastIncomeExcludingTrade() == 4 * gold + 1,
        "recompute gross before credit changes interest");

    cities[0].siphoned_gold = 5;
    inputs.in_anarchy = true;
    inputs.deal_items[{4, 2}] = {0, 7, 30};
    treasury.ChangeGoldDiplomaticDeal({4, 2}, true, inputs);
    int calls = 0;
    const auto attempts = treasury.DoTaxForGold(inputs, [&] {
        ++calls;
        Check(treasury.GetGoldBalance() == -21 * gold + 1 && treasury.GetBankruptcyAmenities() == 3,
            "penalty set before disband and balance reset");
    });
    Check(attempts == 2 && calls == 2 && treasury.GetGoldBalance() == 0, "disband then reset");
    Check(cities[0].siphoned_gold == 2 && treasury.GetLastIncome() == -33 * gold
        && treasury.GetLastIncomeExcludingTrade() == 30 * gold, "anarchy still incurs losses");
    inputs.gold_enabled = false;
    inputs.in_anarchy = false;
    Check(treasury.DoTaxForGold(inputs) == 0 && treasury.GetBankruptcyAmenities() == 3
        && treasury.GetGoldBalance() == 0 && treasury.GetLastIncome() == -33 * gold
        && treasury.GetLastIncomeExcludingTrade() == 30 * gold && cities[0].siphoned_gold == 2,
        "disabled capability leaves treasury and city intact");
}

void CheckGranaryEndpoints() {
    // The two-turn yield is inferred from the saved income. See docs/treasury.md.
    c6::Treasury treasury{0};
    treasury.SetGoldBalance(2560);
    c6::CityGold cities[]{{1792}};
    for (int round = 0; round < 2; ++round) {
        Check(treasury.DoTaxForGold({.cities = cities}) == 0, "granary turn");
    }
    Check(treasury.GetGoldBalance() == 6144 && treasury.GetLastIncome() == 1792
        && treasury.GetLastIncomeExcludingTrade() == 1792 && treasury.GetBankruptcyAmenities() == 0,
        "archived two-turn treasury endpoint");
}

}  // namespace

int main() {
    try {
        CheckBalance();
        CheckLifecycle();
        CheckRateEvents();
        CheckEffects();
        CheckCityQuote();
        CheckYield();
        CheckDeals();
        CheckMaintenance();
        CheckAccounting();
        CheckLiveMaintenance();
        CheckSiphoning();
        CheckPenalties();
        CheckBankruptcyNotices();
        CheckDisband();
        CheckTurn();
        CheckGranaryEndpoints();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Player::Treasury
// XP2 test 0x2b99a40
void test_0x2b99a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b99a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGoldDispersal
// XP2 test 0x2431da0
void test_0x2431da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431da0";
}
// XP2 test 0x248d580
void test_0x248d580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x248d580";
}
// XP2 test 0x234cd20
void test_0x234cd20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234cd20";
}
// XP2 test 0x234cd30
void test_0x234cd30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234cd30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustMultiplyTreasury
// XP2 test 0x2431f20
void test_0x2431f20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431f20";
}
// XP2 test 0x2491670
void test_0x2491670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2491670";
}
// XP2 test 0x234dc20
void test_0x234dc20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234dc20";
}
// XP2 test 0x234dc30
void test_0x234dc30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234dc30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerGoldInterestPercent
// XP2 test 0x24320e0
void test_0x24320e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24320e0";
}
// XP2 test 0x24961f0
void test_0x24961f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24961f0";
}
// XP2 test 0x234ea80
void test_0x234ea80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234ea80";
}
// XP2 test 0x234ea90
void test_0x234ea90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234ea90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent
// XP2 test 0x2437ea0
void test_0x2437ea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437ea0";
}
// XP2 test 0x2600af0
void test_0x2600af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2600af0";
}
// XP2 test 0x23d3d40
void test_0x23d3d40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d3d40";
}
// XP2 test 0x23d3d50
void test_0x23d3d50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d3d50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent
// XP2 test 0x24325d0
void test_0x24325d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24325d0";
}
// XP2 test 0x24a2780
void test_0x24a2780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24a2780";
}
// XP2 test 0x2351e80
void test_0x2351e80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2351e80";
}
// XP2 test 0x2351e90
void test_0x2351e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2351e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMaintenanceDiscount
// XP2 test 0x24332b0
void test_0x24332b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24332b0";
}
// XP2 test 0x24c08c0
void test_0x24c08c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c08c0";
}
// XP2 test 0x2359520
void test_0x2359520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2359520";
}
// XP2 test 0x2359530
void test_0x2359530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2359530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWMDMaintenanceModifier
// XP2 test 0x2436680
void test_0x2436680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436680";
}
// XP2 test 0x25973b0
void test_0x25973b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25973b0";
}
// XP2 test 0x23a9e70
void test_0x23a9e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a9e70";
}
// XP2 test 0x23a9e80
void test_0x23a9e80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a9e80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Gold
// XP2 test 0x28887b0
void test_0x28887b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28887b0";
}
// XP2 test 0x2888360
void test_0x2888360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2888360";
}
// XP2 test 0x28882b0
void test_0x28882b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28882b0";
}
// XP2 test 0x2888fc0
void test_0x2888fc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2888fc0";
}
// XP2 test 0x28890c0
void test_0x28890c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28890c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold: outside stock tests
// XP2 test 0x2be2dd0
// DWARF Rules_Economic.cpp:63; GameCore::Rules::Economic::Get()
void test_2be2dd0() {
    throw "TODO: verify 0x2be2dd0";
}
#endif // XP2 scaffold: outside stock tests
