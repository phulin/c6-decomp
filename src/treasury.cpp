#include "c6/treasury.hpp"
#include "c6/city_yield.hpp"

#include <algorithm>
#include <limits>

namespace c6 {
namespace {

using Int = std::int32_t;
using Wide = std::int64_t;
constexpr Int scale = 256;
constexpr Int full_percent = 100 * scale;

// Ordinary Q8 operations retain the low 32 bits. Only some balance operations saturate.
Int Add(Int left, Int right) {
    return static_cast<Int>(Wide{left} + right);
}

Int Subtract(Int left, Int right) {
    return static_cast<Int>(Wide{left} - right);
}

Int WholeToQ8(Int whole) {
    return static_cast<Int>(Wide{whole} * scale);
}

Int Saturate(Wide value) {
    return static_cast<Int>(std::clamp<Wide>(
        value, std::numeric_limits<Int>::min(), std::numeric_limits<Int>::max()));
}

Wide Percentage(Int amount_q8, Int percent_q8) {
    return Wide{amount_q8} * percent_q8 / full_percent;
}

Int FormationCost(Int cost, Int multiplier_q8) {
    const auto scaled = static_cast<Int>((Wide{WholeToQ8(cost)} * multiplier_q8) >> 8);
    return (scaled >> 8) + ((scaled >> 7) & 1);
}

Int CityIncome(const CityGold& city) {
    return city.rates ? city.rates->GetYield(city.rates->rules.defs.types.gold) : city.yield_q8;
}

}  // namespace

// Linux XP2 RVA 0x2b9c870
Int CityGold::GetSiphonedGold() const noexcept {
    return siphoned_gold;
}

// Linux XP2 RVA 0x2b9c880
void CityGold::ChangeSiphonedGold(Int delta) noexcept {
    siphoned_gold = Add(siphoned_gold, delta);
}

// Linux XP2 RVA 0x206f700
Int Treasury::GetGoldBalance() const noexcept {
    return balance_q8_;
}

// Linux XP2 RVA 0x2b9a3a0
void Treasury::SetGoldBalance(Int balance_q8) {
    if (balance_q8 == balance_q8_) return;
    balance_q8_ = balance_q8;
    if (gold_report) gold_report(player_id_);
    if (gold_signal) gold_signal(player_id_, balance_q8_ >> 8);
}

// Linux XP2 RVA 0x2b9a240
void Treasury::ChangeGoldBalance(Int delta_q8) {
    SetGoldBalance(Saturate(Wide{balance_q8_} + delta_q8));
}

// Linux XP2 RVA 0x2b9ad80
void Treasury::MultiplyGoldBalance(Int percent_q8) {
    SetGoldBalance(Saturate(Percentage(balance_q8_, Add(full_percent, percent_q8))));
}

// Linux XP2 RVA 0x2b9b1f0 (unit), 0x2b9b270 (building), 0x2b9b380 (district)
bool Treasury::CanAfford(std::optional<Int> city_quote) const noexcept {
    return city_quote && *city_quote <= (balance_q8_ >> 8);
}

Int Treasury::GetGoldRateChange() const noexcept {
    return rate_q8_;
}

void Treasury::ChangeGoldRateChange(Int delta_q8) noexcept {
    SetGoldRateChange(Add(rate_q8_, delta_q8));
}

void Treasury::SetGoldRateChange(Int rate_q8) noexcept {
    rate_q8_ = rate_q8;
}

Int Treasury::GetGoldInterestPercent() const noexcept {
    return interest_percent_q8_;
}

void Treasury::ChangeGoldInterestPercent(Int delta_q8) noexcept {
    interest_percent_q8_ = std::max<Int>(0, Add(interest_percent_q8_, delta_q8));
}

Int Treasury::GetLastIncome() const noexcept {
    return income_q8_;
}

Int Treasury::GetLastIncomeExcludingTrade() const noexcept {
    return excluding_trade_q8_;
}

Int Treasury::GetBankruptcyAmenities() const noexcept {
    return bankruptcy_amenities_;
}

void Treasury::ChangeGoldDiplomaticDeal(GoldDealKey key, bool add, const TreasuryInputs& inputs) {
    if (add) {
        deals_.push_back(key);
    } else {
        std::erase(deals_, key);
    }
    CalculateGoldYieldExcludingTrade(inputs);
}

// Linux XP2 RVA 0x2b99e90
Int Treasury::GetGoldYield(const TreasuryInputs& inputs) const {
    return CalculateGoldYield(inputs).Value();
}

// Linux XP2 RVA 0x2b9a450
GameAttribute Treasury::CalculateGoldYield(const TreasuryInputs& inputs) const {
    GameAttribute result;
    if (inputs.in_anarchy) return result;
    auto& base = result.base.total_q8;
    for (const auto& city : inputs.cities) {
        base = Add(base, CityIncome(city));
    }
    if (inputs.park_gold_per_tourism > 0) {
        Int parks = 0;
        for (const auto& city : inputs.cities) {
            const auto amount = Wide{city.park_tourism} * inputs.park_gold_per_tourism;
            parks = Add(parks, static_cast<Int>(amount));
        }
        base = Add(base, WholeToQ8(parks));
    }
    base = Add(base, inputs.beliefs_q8);
    base = Add(base, inputs.tokens_q8);
    base = Add(base, inputs.tributaries_q8);
    for (const auto& key : deals_) {
        const auto item = inputs.deal_items.find(key);
        if (item != inputs.deal_items.end() && item->second.to_player == player_id_) {
            base = Add(base, WholeToQ8(item->second.gold));
        }
    }
    base = Add(base, WholeToQ8(inputs.delegations));
    base = Add(base, WholeToQ8(inputs.embassies));
    if (inputs.monopolies > 0) {
        base = Add(base, WholeToQ8(inputs.monopolies));
    }
    if (interest_percent_q8_ > 0) {
        const auto interest = static_cast<Int>(Percentage(balance_q8_, interest_percent_q8_));
        base = Add(base, std::min(interest, 1000 * scale));
    }
    base = Add(base, rate_q8_);

    result.modifier.total_q8 = Add(inputs.tributaries_percent_q8, inputs.great_people_percent_q8);
    return result;
}

Int Treasury::CalculateGoldYieldExcludingTrade(const TreasuryInputs& inputs) {
    excluding_trade_q8_ = GetGoldYield(inputs);
    for (const auto& key : deals_) {
        const auto item = inputs.deal_items.find(key);
        if (item == inputs.deal_items.end()) {
            continue;
        }
        const auto& deal = item->second;
        const auto amount = WholeToQ8(deal.gold);
        if (deal.to_player == player_id_) {
            excluding_trade_q8_ = Subtract(excluding_trade_q8_, amount);
        } else if (deal.from_player == player_id_) {
            excluding_trade_q8_ = Add(excluding_trade_q8_, amount);
        }
    }
    return excluding_trade_q8_;
}

Int Treasury::CalculateMaintenanceFromCities(std::span<const CityGold> cities) {
    Int total = 0;
    for (const auto& city : cities) {
        for (const auto cost : city.building_costs) {
            total = Add(total, WholeToQ8(cost));
        }
        for (const auto& district : city.districts) {
            if (district.present && !district.all_pillaged) {
                total = Add(total, WholeToQ8(district.cost));
            }
        }
    }
    return total;
}

Int Treasury::CalculateUnitMaintenance(std::span<const UnitUpkeep> units) const {
    Int total = 0;
    const auto charge = [&](Int cost, Int count) {
        if (cost > maintenance_discount_per_unit) {
            const auto net = Subtract(cost, maintenance_discount_per_unit);
            total = Add(total, WholeToQ8(static_cast<Int>(Wide{net} * count)));
        }
    };
    for (const auto& unit : units) {
        if (unit.cost > 0) {
            charge(unit.cost, unit.singles);
            charge(FormationCost(unit.cost, 384), unit.corps);
            charge(FormationCost(unit.cost, 512), unit.armies);
        }
    }
    return total;
}

Int Treasury::CalculateWMDMaintenance(std::span<const WmdUpkeep> wmds) const {
    const auto factor = wmd_maintenance_modifier > 0
        ? WholeToQ8(wmd_maintenance_modifier) / 100 : scale;
    Int total = 0;
    for (const auto& type : wmds) {
        if (type.cost > 0) {
            const auto cost = WholeToQ8(static_cast<Int>(Wide{type.cost} * type.count));
            total = Add(total, static_cast<Int>((Wide{cost} * factor) >> 8));
        }
    }
    return total;
}

Int Treasury::GetTotalMaintenance(const TreasuryInputs& inputs) const {
    auto total = CalculateMaintenanceFromCities(inputs.cities);
    total = Add(total, CalculateUnitMaintenance(inputs.units));
    total = Add(total, CalculateWMDMaintenance(inputs.wmds));
    for (const auto& key : deals_) {
        const auto item = inputs.deal_items.find(key);
        if (item != inputs.deal_items.end() && item->second.from_player == player_id_) {
            total = Add(total, WholeToQ8(item->second.gold));
        }
    }
    return total;
}

// Linux XP2 RVA 0x2b99ee0
Int Treasury::ApplySiphonLosses(std::span<CityGold> cities) {
    Int losses = 0;
    for (auto& city : cities) {
        if (const auto pending = city.GetSiphonedGold(); pending > 0) {
            const auto amount = std::min(pending, CityIncome(city) >> 8);
            losses = Add(losses, WholeToQ8(amount));
            city.ChangeSiphonedGold(Subtract(0, amount));
        }
    }
    return losses;
}

std::uint32_t Treasury::SelectUnitToDisband(std::span<const DisbandCandidate> units) const {
    std::uint32_t id = 0;
    auto fewest_children = std::numeric_limits<Int>::max();
    auto fewest_promotions = std::numeric_limits<Int>::max();
    for (const auto& unit : units) {
        if (unit.cost <= 0 || unit.cost <= maintenance_discount_per_unit) {
            continue;
        }
        // Each new minimum independently replaces the selection.
        if (unit.children < fewest_children) {
            fewest_children = unit.children;
            id = unit.id;
        }
        if (unit.promotions < fewest_promotions) {
            fewest_promotions = unit.promotions;
            id = unit.id;
        }
    }
    return id;
}

Int Treasury::ApplyBankruptcyPenalties(const std::function<void()>& disband) {
    const auto balance = balance_q8_ >> 8;
    if (balance >= 0) {
        return 0;
    }
    const auto attempts = balance / -10;
    bankruptcy_amenities_ = 1 + attempts;
    if (disband) {
        for (Int i = 0; i < attempts; ++i) {
            disband();
        }
    }
    return attempts;
}

Int Treasury::DoTaxForGold(const TreasuryInputs& inputs, const std::function<void()>& disband) {
    if (!inputs.gold_enabled) {
        return 0;
    }
    income_q8_ = GetGoldYield(inputs);
    income_q8_ = Subtract(income_q8_, ApplySiphonLosses(inputs.cities));
    income_q8_ = Subtract(income_q8_, GetTotalMaintenance(inputs));
    CalculateGoldYieldExcludingTrade(inputs);
    ChangeGoldBalance(income_q8_);
    if (balance_q8_ < 0) {
        const auto attempts = ApplyBankruptcyPenalties(disband);
        SetGoldBalance(0);
        return attempts;
    }
    bankruptcy_amenities_ = 0;
    return 0;
}

}  // namespace c6
