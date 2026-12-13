#include "c6/treasury.hpp"
#include "c6/city_yield.hpp"
#include "c6/climate.hpp"
#include "c6/score.hpp"
#include "c6/stats.hpp"
#include "c6/unit_lifetime.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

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

// Linux XP2 RVA 0x2b99570
Treasury::Treasury(Int player_id) noexcept : player_id_(player_id) {}

// Linux XP2 RVA 0x2b9c7f0
Int Treasury::GetPlayer() const noexcept {
    return player_id_;
}

// Linux XP2 RVA 0x2b99af0
void Treasury::Initialize(Int player_id, bool participant) {
    player_id_ = player_id;
    Reset();
    archive_id = participant ? 0x240000u | static_cast<std::uint16_t>(GetPlayer()) : UINT32_MAX;
}

// Linux XP2 RVA 0x2b99b90
void Treasury::Reset() {
    balance_q8_ = 0;
    rate_q8_ = 0;
    excluding_trade_q8_ = 0;
    income_q8_ = 0;
    interest_percent_q8_ = 0;
    maintenance_discount_per_unit = 0;
    bankruptcy_amenities_ = 0;
    upgrade_discount_ = 0;
    wmd_maintenance_modifier = 0;
    levied_upgrade_discount_ = 0;
    dispersal_gold_q8.clear(); // missing entries in the sparse improvement table read as zero
    deals_.clear();
}

// Linux XP2 RVA 0x2b99cf0
void Treasury::Uninitialize() {
    dispersal_gold_q8.clear();
    deals_.clear();
    archive_id = UINT32_MAX;
}

// Linux XP2 RVA 0x24212f0
void Treasury::ChangeGoldDispersalForImprovement(Int type, Int delta_q8) {
    auto& amount = dispersal_gold_q8[type];
    amount = Add(amount, delta_q8);
}

// Linux XP2 RVA 0x20a8db0
Int Treasury::GetMaintDiscountPerUnit() const noexcept {
    return maintenance_discount_per_unit;
}

// Linux XP2 RVA 0x243b960
void Treasury::SetMaintDiscountPerUnit(Int value) noexcept {
    maintenance_discount_per_unit = value;
}

// Linux XP2 RVA 0x2422c10
void Treasury::ChangeMaintDiscountPerUnit(Int delta) noexcept {
    SetMaintDiscountPerUnit(Add(maintenance_discount_per_unit, delta));
}

// Linux XP2 RVA 0x2b9cdc0
Int Treasury::GetMaintDiscountPerWMDModifier() const noexcept {
    return wmd_maintenance_modifier;
}

// Linux XP2 RVA 0x24290c0
void Treasury::ChangeMaintDiscountPerWMDModifier(Int delta) noexcept {
    wmd_maintenance_modifier = Add(wmd_maintenance_modifier, delta);
}

// Linux XP2 RVA 0x2bf5460
Int Treasury::GetUnitUpgradeDiscountPercent() const noexcept {
    return upgrade_discount_;
}

// Linux XP2 RVA 0x243b490
void Treasury::SetUnitUpgradeDiscountPercent(Int value) noexcept {
    upgrade_discount_ = value;
}

// Linux XP2 RVA 0x2421c20
void Treasury::ChangeUnitUpgradeDiscountPercent(Int delta) noexcept {
    SetUnitUpgradeDiscountPercent(Add(upgrade_discount_, delta));
}

// Linux XP2 RVA 0x2bf5480
Int Treasury::GetLeviedUnitUpgradeDiscountPercent() const noexcept {
    return levied_upgrade_discount_;
}

// Linux XP2 RVA 0x243ce10
void Treasury::SetLeviedUnitUpgradeDiscountPercent(Int value) noexcept {
    levied_upgrade_discount_ = value;
}

// Linux XP2 RVA 0x242c520
void Treasury::ChangeLeviedUnitUpgradeDiscountPercent(Int delta) noexcept {
    SetLeviedUnitUpgradeDiscountPercent(Add(levied_upgrade_discount_, delta));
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

// Common comparison for the four city lookups in purchase.cpp.
bool Treasury::CanAfford(std::optional<Int> city_quote) const noexcept {
    return city_quote && *city_quote <= (balance_q8_ >> 8);
}

// Linux XP2 RVA 0x2b3d410
Int Treasury::GetGoldRateChange() const noexcept {
    return rate_q8_;
}

// Linux XP2 RVA 0x2b35590
void Treasury::ChangeGoldRateChange(Int delta_q8) {
    SetGoldRateChange(Add(GetGoldRateChange(), delta_q8));
}

// Linux XP2 RVA 0x2b9ac30
void Treasury::SetGoldRateChange(Int rate_q8) {
    if (rate_q8 == GetGoldRateChange()) return;
    rate_q8_ = rate_q8;
    if (gold_report) gold_report(player_id_);
    if (gold_signal) gold_signal(player_id_, balance_q8_ >> 8);
}

// Linux XP2 RVA 0x2b9c960
Int Treasury::GetGoldInterestPercent() const noexcept {
    return interest_percent_q8_;
}

// Linux XP2 RVA 0x2b9ad00
void Treasury::ChangeGoldInterestPercent(Int delta_q8) noexcept {
    interest_percent_q8_ = std::max<Int>(0, Add(interest_percent_q8_, delta_q8));
}

// Linux XP2 RVA 0x20a8d60
Int Treasury::GetLastIncome() const noexcept {
    return income_q8_;
}

// Linux XP2 RVA 0x206f350
Int Treasury::GetLastIncomeExcludingTrade() const noexcept {
    return excluding_trade_q8_;
}

// Linux XP2 RVA 0x271a2d0
Int Treasury::GetBankruptcyAmenities() const noexcept {
    return bankruptcy_amenities_;
}

// Linux XP2 RVA 0x2b9b140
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

// Linux XP2 RVA 0x2b9a0c0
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

namespace {
using Source = MaintenanceStep::Source;

Int CountedCost(Int cost, Int count) {
    return WholeToQ8(static_cast<Int>(Wide{cost} * count));
}

Int BarrierUpkeep(const CityGold& city, const BuildingUpkeep& def) {
    if (!city.climate || !city.climate->map)
        throw std::invalid_argument("flood barrier upkeep requires a climate map");
    return city.climate->GetFloodBarrierCostMultiplier(*city.climate->map, city.record->key,
                                                       def.per_tile, def.per_sea_level);
}
}  // namespace

// Linux XP2 RVA 0x2868500
Int CityGold::GetBuildingMaintenance(Int type) const {
    if (static_cast<std::size_t>(type) >= buildings.size() || !record ||
        !record->buildings.HasBuilding(type) || record->buildings.IsPillaged(type)) return 0;
    const auto& def = buildings[type];
    return def.per_tile > 0 && def.per_sea_level > 0 ? BarrierUpkeep(*this, def) : def.cost;
}

// Linux XP2 RVA 0x2b9b6d0
Int Treasury::CalculateMaintenanceFromCities(std::span<const CityGold> cities, MaintenanceSteps* steps) {
    if (steps) steps->clear();
    Int total = 0;
    for (std::size_t i = 0; i < cities.size(); ++i) {
        const auto& city = cities[i];
        Int amount = 0;
        if (city.record) {
            for (std::size_t type = 0; type < city.buildings.size(); ++type)
                amount = Add(amount, WholeToQ8(city.GetBuildingMaintenance(static_cast<Int>(type))));
        } else {
            for (const auto cost : city.building_costs) amount = Add(amount, WholeToQ8(cost));
        }
        const auto* live = city.district_state;
        plot_yield::CityState view{};
        if (live) {
            for (const auto* district : live->districts)
                view.districts.push_back(district ? &district->state : nullptr);
        }
        for (std::size_t type = 0; type < city.districts.size(); ++type) {
            const auto& district = city.districts[type];
            const auto index = static_cast<Int>(type);
            if (live ? view.HasDistrict(live->world.defs, index, true, false) && !live->AreAllPillaged(index)
                     : district.present && !district.all_pillaged)
                amount = Add(amount, WholeToQ8(district.cost));
        }
        total = Add(total, amount);
        if (steps && amount) steps->push_back({Source::city, amount, static_cast<Int>(i)});
    }
    return total;
}

// Linux XP2 RVA 0x2b9b940
Int Treasury::CalculateUnitMaintenance(std::span<const UnitUpkeep> units, MaintenanceSteps* steps,
                                       const stats::Stats* stats) const {
    if (steps) steps->clear();
    Int total = 0;
    const auto discount = GetMaintDiscountPerUnit();
    for (std::size_t i = 0; i < units.size(); ++i) {
        const auto& unit = units[i];
        if (unit.cost <= 0) continue;
        const auto charge = [&](Int cost, Int formation, Int count) {
            if (cost <= discount) return;
            const auto type = static_cast<Int>(i);
            if (stats) count = stats->GetNumUnitsOfType(type, formation, false, false);
            const auto amount = CountedCost(Subtract(cost, discount), count);
            total = Add(total, amount);
            if (steps && amount)
                steps->push_back({Source::unit, amount, type, cost, discount, count, formation});
        };
        charge(unit.cost, 0, unit.singles);
        charge(FormationCost(unit.cost, 384), 1, unit.corps);
        charge(FormationCost(unit.cost, 512), 2, unit.armies);
    }
    return total;
}

// Linux XP2 RVA 0x2b9bc60
Int Treasury::CalculateWMDMaintenance(std::span<const WmdUpkeep> wmds, MaintenanceSteps* steps) const {
    if (steps) steps->clear();
    const auto modifier = GetMaintDiscountPerWMDModifier();
    const auto factor = modifier > 0 ? WholeToQ8(modifier) / 100 : scale;
    Int total = 0;
    for (std::size_t i = 0; i < wmds.size(); ++i) {
        const auto& type = wmds[i];
        if (type.cost <= 0) continue;
        const auto cost = CountedCost(type.cost, type.count);
        const auto amount = static_cast<Int>((Wide{cost} * factor) >> 8);
        total = Add(total, amount);
        if (steps && amount) steps->push_back({Source::wmd, amount, static_cast<Int>(i)});
    }
    return total;
}

// Linux XP2 RVA 0x2b9be00
Int Treasury::CalculateBuildingMaintenance(std::span<const BuildingUpkeep> buildings,
    const stats::Stats& stats, std::span<const CityGold> cities, MaintenanceSteps* steps) const {
    if (steps) steps->clear();
    Int total = 0;
    for (std::size_t i = 0; i < buildings.size(); ++i) {
        const auto& def = buildings[i];
        const auto type = static_cast<Int>(i);
        Int cost = def.cost, count = 0, amount = 0;
        if (def.per_tile > 0 && def.per_sea_level > 0) {
            for (const auto& city : cities) {
                if (!city.record) throw std::invalid_argument("flood barrier query requires city records");
                const auto& state = city.record->buildings;
                if (!state.HasBuilding(type) || state.IsPillaged(type)) continue;
                amount = Add(amount, WholeToQ8(BarrierUpkeep(city, def)));
                ++count;
            }
            if (amount <= 0) continue;
            cost = 1;
        } else {
            if (cost <= 0) continue;
            count = stats.GetNumBuildingsOfType(type);
            amount = CountedCost(cost, count);
        }
        total = Add(total, amount);
        if (steps && amount) steps->push_back({Source::building, amount, type, cost, 0, count});
    }
    return total;
}

// Linux XP2 RVA 0x2b9c120
Int Treasury::GetBuildingMaintenance(std::span<const BuildingUpkeep> buildings, const stats::Stats& stats,
                                     std::span<const CityGold> cities) const {
    return CalculateBuildingMaintenance(buildings, stats, cities) >> 8;
}

// Linux XP2 RVA 0x2b9c180
Int Treasury::CalculateDistrictMaintenance(std::span<const Int> costs, const score::Player& player,
                                           MaintenanceSteps* steps) const {
    if (steps) steps->clear();
    Int total = 0;
    for (std::size_t i = 0; i < costs.size(); ++i) {
        if (costs[i] <= 0) continue;
        const auto type = static_cast<Int>(i);
        const auto count = player.GetNumDistrictsOfType(type, false, false, false);
        const auto amount = CountedCost(costs[i], count);
        total = Add(total, amount);
        if (steps && amount) steps->push_back({Source::district, amount, type, costs[i], 0, count});
    }
    return total;
}

// Linux XP2 RVA 0x2b9c2b0
Int Treasury::GetDistrictMaintenance(std::span<const Int> costs, const score::Player& player) const {
    return CalculateDistrictMaintenance(costs, player) >> 8;
}

// Linux XP2 RVA 0x2b9c310
Int Treasury::GetUnitMaintenance(std::span<const UnitUpkeep> units, const stats::Stats* stats) const {
    return CalculateUnitMaintenance(units, nullptr, stats) >> 8;
}

// Linux XP2 RVA 0x2b9c370
Int Treasury::GetWMDMaintenance(std::span<const WmdUpkeep> wmds) const {
    return CalculateWMDMaintenance(wmds) >> 8;
}

// Linux XP2 RVA 0x2b9b400
GameAttribute Treasury::CalculateTotalMaintenance(const TreasuryInputs& inputs, MaintenanceSteps* steps) const {
    if (steps) steps->clear();
    GameAttribute result;
    auto& base = result.base.total_q8;
    const auto add = [&](Source source, Int amount) {
        base = Add(base, amount);
        if (steps && amount) steps->push_back({source, amount});
    };
    // XP2 requests untracked subtotals for the first three sources.
    add(Source::cities, CalculateMaintenanceFromCities(inputs.cities));
    add(Source::units, CalculateUnitMaintenance(inputs.units, nullptr, inputs.stats));
    add(Source::wmds, CalculateWMDMaintenance(inputs.wmds));
    MaintenanceSteps details;
    Int outgoing = 0;
    for (const auto& key : deals_) {
        const auto item = inputs.deal_items.find(key);
        if (item == inputs.deal_items.end() || item->second.from_player != player_id_) continue;
        const auto& deal = item->second;
        const auto amount = WholeToQ8(deal.gold);
        outgoing = Add(outgoing, amount);
        if (steps && amount) {
            const auto left = Add(Subtract(deal.duration, inputs.current_turn), deal.enacted_turn);
            details.push_back({.source = Source::deal, .amount_q8 = amount, .index = deal.to_player,
                               .deal = key, .turns_left = left});
        }
    }
    add(Source::deals, outgoing);
    if (steps && outgoing) steps->back().details = std::move(details);
    return result;
}

// Linux XP2 RVA 0x2b9a070
Int Treasury::GetTotalMaintenance(const TreasuryInputs& inputs) const {
    return CalculateTotalMaintenance(inputs).Value();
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

namespace {
struct DisbandSelection {
    std::uint32_t id = 0;
    Int children = std::numeric_limits<Int>::max();
    Int promotions = std::numeric_limits<Int>::max();

    void Consider(const DisbandCandidate& unit) {
        // Each new minimum independently replaces the selection.
        if (unit.children < children) {
            children = unit.children;
            id = unit.id;
        }
        if (unit.promotions < promotions) {
            promotions = unit.promotions;
            id = unit.id;
        }
    }
};

Int SubsequentPenalties(Int balance, Int threshold, Int interval) {
    if (!interval) throw std::invalid_argument("zero bankruptcy interval");
    return static_cast<Int>(Wide{Subtract(balance, threshold)} / interval);
}
}  // namespace

// Convenience query for a resolved roster, sharing the two independent minima.
std::uint32_t Treasury::SelectUnitToDisband(std::span<const DisbandCandidate> units) const {
    DisbandSelection selected;
    for (const auto& unit : units) {
        if (unit.cost > 0 && unit.cost > GetMaintDiscountPerUnit()) selected.Consider(unit);
    }
    return selected.id;
}

// Linux XP2 RVA 0x2b9ae00
void Treasury::DisbandUnit(unit_lifetime::Manager& manager, std::span<const UnitUpkeep> definitions) const {
    auto& player = manager.world.grants.players.at(GetPlayer());
    DisbandSelection selected;
    for (const auto& [id, unit] : player.units) {
        const auto type = unit.GetType();
        if (static_cast<std::size_t>(type) >= definitions.size())
            throw std::out_of_range("missing unit upkeep definition");
        const Int cost = definitions[type].cost;
        if (cost <= 0 || cost <= GetMaintDiscountPerUnit()) continue;
        const auto children = manager.pairings.GetNumChildren(unit_lifetime::GetComponentID(unit));
        selected.Consider({id, cost, static_cast<Int>(children), static_cast<Int>(unit.promotions.size())});
    }
    if (!selected.id) return;
    auto* unit = player.FindByID(selected.id);
    if (!unit) return;
    const auto location = unit->operations.location;
    manager.Kill(unit, true, -1);
    if (notify) notify({TreasuryNotice::Type::disband, unit->owner, location, unit->GetType()});
}

// Linux XP2 RVA 0x2b9a280
Int Treasury::ApplyBankruptcyPenalties(const std::function<void()>& disband) {
    const auto balance = balance_q8_ >> 8;
    if (balance >= 0) return 0;
    const auto& rules = bankruptcy_rules;
    if (balance <= rules.amenity_line) {
        bankruptcy_amenities_ = 1;
        const auto extra = SubsequentPenalties(balance, rules.amenity_line, rules.amenity_interval);
        bankruptcy_amenities_ = Add(bankruptcy_amenities_, extra);
    }
    Int attempts = 0;
    if (balance <= rules.disband_line) {
        const auto extra = SubsequentPenalties(balance, rules.disband_line, rules.disband_interval);
        if (extra >= 0) {
            attempts = Add(extra, 1);
            if (disband) {
                for (Int i = 0; i < attempts; ++i) disband();
            }
        }
    }
    if (notify) notify({TreasuryNotice::Type::bankruptcy, GetPlayer()});
    return attempts;
}

// Linux XP2 RVA 0x2b99d30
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
        const auto attempts = inputs.unit_manager && !disband
            ? ApplyBankruptcyPenalties([&] { DisbandUnit(*inputs.unit_manager, inputs.units); })
            : ApplyBankruptcyPenalties(disband);
        SetGoldBalance(0);
        return attempts;
    }
    bankruptcy_amenities_ = 0;
    return 0;
}

// Linux XP2 RVA 0x234dc40
bool AdjustMultiplyTreasury::Initialize(std::optional<Int> amount_q8) {
    percent_q8 = WholeToQ8(amount_q8.value_or(0) >> 8);
    return true;
}

// Linux XP2 RVA 0x234dcd0
bool AdjustMultiplyTreasury::Apply(Treasury& treasury) const {
    treasury.MultiplyGoldBalance(percent_q8);
    return false;
}

// Linux XP2 RVA 0x234dd10
bool AdjustMultiplyTreasury::Remove(Treasury&) const {
    return false;
}

// Linux XP2 RVA 0x234dd20
bool AdjustMultiplyTreasury::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x234eaa0
bool AdjustPlayerGoldInterestPercent::Initialize(std::optional<Int> amount_q8) {
    percent_q8 = amount_q8.value_or(0);
    return true;
}

// Linux XP2 RVA 0x234eb30
bool AdjustPlayerGoldInterestPercent::Apply(Treasury& treasury) const {
    treasury.ChangeGoldInterestPercent(percent_q8);
    return true;
}

// Linux XP2 RVA 0x234eb70
bool AdjustPlayerGoldInterestPercent::Remove(Treasury& treasury) const {
    treasury.ChangeGoldInterestPercent(Subtract(0, percent_q8));
    return true;
}

// Linux XP2 RVA 0x234cd40
bool AdjustGoldDispersal::Initialize(Int type, std::optional<Int> amount_q8) {
    improvement = type;
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x234ce00
bool AdjustGoldDispersal::Apply(Treasury& treasury) const {
    if (improvement != -1) treasury.ChangeGoldDispersalForImprovement(improvement, WholeToQ8(amount));
    return true;
}

// Linux XP2 RVA 0x234ce50
bool AdjustGoldDispersal::Remove(Treasury& treasury) const {
    if (improvement != -1)
        treasury.ChangeGoldDispersalForImprovement(improvement, WholeToQ8(Subtract(0, amount)));
    return true;
}

// Linux XP2 RVA 0x2359540
bool AdjustUnitMaintenanceDiscount::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23595c0
bool AdjustUnitMaintenanceDiscount::Apply(Treasury& treasury) const {
    treasury.ChangeMaintDiscountPerUnit(amount);
    return true;
}

// Linux XP2 RVA 0x23595e0
bool AdjustUnitMaintenanceDiscount::Remove(Treasury& treasury) const {
    treasury.ChangeMaintDiscountPerUnit(Subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x23a9e90
bool AdjustWMDMaintenanceModifier::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a9f10
bool AdjustWMDMaintenanceModifier::Apply(Treasury& treasury) const {
    treasury.ChangeMaintDiscountPerWMDModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a9f30
bool AdjustWMDMaintenanceModifier::Remove(Treasury& treasury) const {
    treasury.ChangeMaintDiscountPerWMDModifier(Subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2351ea0
bool AdjustPlayerUnitUpgradeDiscountPercent::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2351f20
bool AdjustPlayerUnitUpgradeDiscountPercent::Apply(Treasury& treasury) const {
    treasury.ChangeUnitUpgradeDiscountPercent(amount);
    return true;
}

// Linux XP2 RVA 0x2351f40
bool AdjustPlayerUnitUpgradeDiscountPercent::Remove(Treasury& treasury) const {
    treasury.ChangeUnitUpgradeDiscountPercent(Subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d3d60
bool AdjustPlayerLeviedUnitUpgradeDiscountPercent::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d3de0
bool AdjustPlayerLeviedUnitUpgradeDiscountPercent::Apply(Treasury& treasury) const {
    treasury.ChangeLeviedUnitUpgradeDiscountPercent(amount);
    return true;
}

// Linux XP2 RVA 0x23d3e00
bool AdjustPlayerLeviedUnitUpgradeDiscountPercent::Remove(Treasury& treasury) const {
    treasury.ChangeLeviedUnitUpgradeDiscountPercent(Subtract(0, amount));
    return true;
}

}  // namespace c6

#if 0 // XP2 scaffold
// GameCore::Player::Treasury
// XP2 pending 0x2b99a40
c6::Treasury::~Treasury() {
    throw "TODO: reconstruct 0x2b99a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGoldDispersal
// XP2 pending 0x2431da0
c6::AdjustGoldDispersal::~AdjustGoldDispersal() {
    throw "TODO: reconstruct 0x2431da0";
}
// XP2 pending 0x248d580
c6::AdjustGoldDispersal::AdjustGoldDispersal() {
    throw "TODO: reconstruct 0x248d580";
}
// XP2 pending 0x234cd20
const char * c6::AdjustGoldDispersal::GetTypeName() {
    throw "TODO: reconstruct 0x234cd20";
}
// XP2 pending 0x234cd30
void c6::AdjustGoldDispersal::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234cd30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustMultiplyTreasury
// XP2 pending 0x2431f20
c6::AdjustMultiplyTreasury::~AdjustMultiplyTreasury() {
    throw "TODO: reconstruct 0x2431f20";
}
// XP2 pending 0x2491670
c6::AdjustMultiplyTreasury::AdjustMultiplyTreasury() {
    throw "TODO: reconstruct 0x2491670";
}
// XP2 pending 0x234dc20
const char * c6::AdjustMultiplyTreasury::GetTypeName() {
    throw "TODO: reconstruct 0x234dc20";
}
// XP2 pending 0x234dc30
void c6::AdjustMultiplyTreasury::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234dc30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerGoldInterestPercent
// XP2 pending 0x24320e0
c6::AdjustPlayerGoldInterestPercent::~AdjustPlayerGoldInterestPercent() {
    throw "TODO: reconstruct 0x24320e0";
}
// XP2 pending 0x24961f0
c6::AdjustPlayerGoldInterestPercent::AdjustPlayerGoldInterestPercent() {
    throw "TODO: reconstruct 0x24961f0";
}
// XP2 pending 0x234ea80
const char * c6::AdjustPlayerGoldInterestPercent::GetTypeName() {
    throw "TODO: reconstruct 0x234ea80";
}
// XP2 pending 0x234ea90
void c6::AdjustPlayerGoldInterestPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234ea90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent
// XP2 pending 0x2437ea0
c6::AdjustPlayerLeviedUnitUpgradeDiscountPercent::~AdjustPlayerLeviedUnitUpgradeDiscountPercent() {
    throw "TODO: reconstruct 0x2437ea0";
}
// XP2 pending 0x2600af0
c6::AdjustPlayerLeviedUnitUpgradeDiscountPercent::AdjustPlayerLeviedUnitUpgradeDiscountPercent() {
    throw "TODO: reconstruct 0x2600af0";
}
// XP2 pending 0x23d3d40
const char * c6::AdjustPlayerLeviedUnitUpgradeDiscountPercent::GetTypeName() {
    throw "TODO: reconstruct 0x23d3d40";
}
// XP2 pending 0x23d3d50
void c6::AdjustPlayerLeviedUnitUpgradeDiscountPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d3d50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent
// XP2 pending 0x24325d0
c6::AdjustPlayerUnitUpgradeDiscountPercent::~AdjustPlayerUnitUpgradeDiscountPercent() {
    throw "TODO: reconstruct 0x24325d0";
}
// XP2 pending 0x24a2780
c6::AdjustPlayerUnitUpgradeDiscountPercent::AdjustPlayerUnitUpgradeDiscountPercent() {
    throw "TODO: reconstruct 0x24a2780";
}
// XP2 pending 0x2351e80
const char * c6::AdjustPlayerUnitUpgradeDiscountPercent::GetTypeName() {
    throw "TODO: reconstruct 0x2351e80";
}
// XP2 pending 0x2351e90
void c6::AdjustPlayerUnitUpgradeDiscountPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2351e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMaintenanceDiscount
// XP2 pending 0x24332b0
c6::AdjustUnitMaintenanceDiscount::~AdjustUnitMaintenanceDiscount() {
    throw "TODO: reconstruct 0x24332b0";
}
// XP2 pending 0x24c08c0
c6::AdjustUnitMaintenanceDiscount::AdjustUnitMaintenanceDiscount() {
    throw "TODO: reconstruct 0x24c08c0";
}
// XP2 pending 0x2359520
const char * c6::AdjustUnitMaintenanceDiscount::GetTypeName() {
    throw "TODO: reconstruct 0x2359520";
}
// XP2 pending 0x2359530
void c6::AdjustUnitMaintenanceDiscount::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2359530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWMDMaintenanceModifier
// XP2 pending 0x2436680
c6::AdjustWMDMaintenanceModifier::~AdjustWMDMaintenanceModifier() {
    throw "TODO: reconstruct 0x2436680";
}
// XP2 pending 0x25973b0
c6::AdjustWMDMaintenanceModifier::AdjustWMDMaintenanceModifier() {
    throw "TODO: reconstruct 0x25973b0";
}
// XP2 pending 0x23a9e70
const char * c6::AdjustWMDMaintenanceModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23a9e70";
}
// XP2 pending 0x23a9e80
void c6::AdjustWMDMaintenanceModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a9e80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Gold
// XP2 pending 0x28887b0
int c6::CityGold::GetPurchaseCostByHash(GameCore::YieldTypes ePurchaseYield, GameCore::HashID itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    throw "TODO: reconstruct 0x28887b0";
}
// XP2 pending 0x2888360
bool c6::CityGold::IsUnitFaithPurchaseEnabled(GameCore::HashID itemHash) const {
    throw "TODO: reconstruct 0x2888360";
}
// XP2 pending 0x28882b0
bool c6::CityGold::IsBuildingFaithPurchaseEnabled(GameCore::HashID itemHash) const {
    throw "TODO: reconstruct 0x28882b0";
}
// XP2 pending 0x2888fc0
bool c6::CityGold::CanPlaceUnitByHash(GameCore::HashID hID) const {
    throw "TODO: reconstruct 0x2888fc0";
}
// XP2 pending 0x28890c0
AutoVariableString c6::CityGold::toString() const {
    throw "TODO: reconstruct 0x28890c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold: outside stock definitions
// XP2 pending 0x2be2dd0
// DWARF Rules_Economic.cpp:63
GameCore::Rules::Economic::Instance & GameCore::Rules::Economic::Get() {
    throw "TODO: reconstruct 0x2be2dd0";
}
#endif // XP2 scaffold: outside stock definitions
