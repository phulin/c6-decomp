#include "c6/treasury.hpp"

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
        CheckCityQuote();
        CheckYield();
        CheckDeals();
        CheckMaintenance();
        CheckSiphoning();
        CheckPenalties();
        CheckTurn();
        CheckGranaryEndpoints();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
