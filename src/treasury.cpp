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
    /* XP2 assembly
    0x2b99a40: push   rbx
    0x2b99a41: mov    rbx,rdi
    0x2b99a44: lea    rdi,[rbx+0x1b8]
    0x2b99a4b: call   1f6f7e0 <FAutoVariable<Types::Vector<std::__1::pair<unsigned int, unsigned int>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99a50: lea    rdi,[rbx+0x190]
    0x2b99a57: call   1e9d180 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99a5c: lea    rdi,[rbx+0x178]
    0x2b99a63: call   1f7bd90 <FAutoVariable<int, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99a68: lea    rdi,[rbx+0x160]
    0x2b99a6f: call   1f7bd90 <FAutoVariable<int, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99a74: lea    rdi,[rbx+0x148]
    0x2b99a7b: call   1f7bd90 <FAutoVariable<int, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99a80: lea    rdi,[rbx+0x130]
    0x2b99a87: call   1f7bd90 <FAutoVariable<int, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99a8c: lea    rdi,[rbx+0x118]
    0x2b99a93: call   1f7bd90 <FAutoVariable<int, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99a98: lea    rdi,[rbx+0x100]
    0x2b99a9f: call   1ea49f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99aa4: lea    rdi,[rbx+0xe8]
    0x2b99aab: call   1ea49f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99ab0: lea    rdi,[rbx+0xd0]
    0x2b99ab7: call   1ea49f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99abc: lea    rdi,[rbx+0xb8]
    0x2b99ac3: call   1ea49f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99ac8: lea    rdi,[rbx+0xa0]
    0x2b99acf: call   1ea49f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99ad4: lea    rdi,[rbx+0x98]
    0x2b99adb: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b99ae0: mov    rdi,rbx
    0x2b99ae3: pop    rbx
    0x2b99ae4: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x2b99a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGoldDispersal
// XP2 pending 0x2431da0
c6::AdjustGoldDispersal::~AdjustGoldDispersal() {
    /* XP2 assembly
    0x2431da0: push   rbx
    0x2431da1: mov    rbx,rdi
    0x2431da4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431da9: mov    rdi,rbx
    0x2431dac: pop    rbx
    0x2431dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431da0";
}
// XP2 pending 0x248d580
c6::AdjustGoldDispersal::AdjustGoldDispersal() {
    /* XP2 assembly
    0x248d580: push   rbx
    0x248d581: mov    rbx,rdi
    0x248d584: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248d589: mov    rax,QWORD PTR [rip+0x1687e88]        # 3b15418 <vtable for GameEffects::Effects::AdjustGoldDispersal+0xd7750>
    0x248d590: add    rax,0x10
    0x248d594: mov    QWORD PTR [rbx],rax
    0x248d597: pop    rbx
    0x248d598: ret
    */
    throw "TODO: reconstruct 0x248d580";
}
// XP2 pending 0x234cd20
const char * c6::AdjustGoldDispersal::GetTypeName() {
    /* XP2 assembly
    0x234cd20: lea    rax,[rip+0xb4affa]        # 2e97d21 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x25f1>
    0x234cd27: ret
    */
    throw "TODO: reconstruct 0x234cd20";
}
// XP2 pending 0x234cd30
void c6::AdjustGoldDispersal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234cd30: ret
    */
    throw "TODO: reconstruct 0x234cd30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustMultiplyTreasury
// XP2 pending 0x2431f20
c6::AdjustMultiplyTreasury::~AdjustMultiplyTreasury() {
    /* XP2 assembly
    0x2431f20: push   rbx
    0x2431f21: mov    rbx,rdi
    0x2431f24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431f29: mov    rdi,rbx
    0x2431f2c: pop    rbx
    0x2431f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431f20";
}
// XP2 pending 0x2491670
c6::AdjustMultiplyTreasury::AdjustMultiplyTreasury() {
    /* XP2 assembly
    0x2491670: push   rbx
    0x2491671: mov    rbx,rdi
    0x2491674: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2491679: mov    rax,QWORD PTR [rip+0x168cde8]        # 3b1e468 <vtable for GameEffects::Effects::AdjustMultiplyTreasury+0xe0030>
    0x2491680: add    rax,0x10
    0x2491684: mov    QWORD PTR [rbx],rax
    0x2491687: add    rbx,0x8
    0x249168b: mov    rdi,rbx
    0x249168e: pop    rbx
    0x249168f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x2491670";
}
// XP2 pending 0x234dc20
const char * c6::AdjustMultiplyTreasury::GetTypeName() {
    /* XP2 assembly
    0x234dc20: lea    rax,[rip+0xb4a1c4]        # 2e97deb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x26bb>
    0x234dc27: ret
    */
    throw "TODO: reconstruct 0x234dc20";
}
// XP2 pending 0x234dc30
void c6::AdjustMultiplyTreasury::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234dc30: ret
    */
    throw "TODO: reconstruct 0x234dc30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerGoldInterestPercent
// XP2 pending 0x24320e0
c6::AdjustPlayerGoldInterestPercent::~AdjustPlayerGoldInterestPercent() {
    /* XP2 assembly
    0x24320e0: push   rbx
    0x24320e1: mov    rbx,rdi
    0x24320e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24320e9: mov    rdi,rbx
    0x24320ec: pop    rbx
    0x24320ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24320e0";
}
// XP2 pending 0x24961f0
c6::AdjustPlayerGoldInterestPercent::AdjustPlayerGoldInterestPercent() {
    /* XP2 assembly
    0x24961f0: push   rbx
    0x24961f1: mov    rbx,rdi
    0x24961f4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24961f9: mov    rax,QWORD PTR [rip+0x16719e0]        # 3b07be0 <vtable for GameEffects::Effects::AdjustPlayerGoldInterestPercent+0xc8ee8>
    0x2496200: add    rax,0x10
    0x2496204: mov    QWORD PTR [rbx],rax
    0x2496207: add    rbx,0x8
    0x249620b: mov    rdi,rbx
    0x249620e: pop    rbx
    0x249620f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x24961f0";
}
// XP2 pending 0x234ea80
const char * c6::AdjustPlayerGoldInterestPercent::GetTypeName() {
    /* XP2 assembly
    0x234ea80: lea    rax,[rip+0xb49561]        # 2e97fe8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b8>
    0x234ea87: ret
    */
    throw "TODO: reconstruct 0x234ea80";
}
// XP2 pending 0x234ea90
void c6::AdjustPlayerGoldInterestPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234ea90: ret
    */
    throw "TODO: reconstruct 0x234ea90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent
// XP2 pending 0x2437ea0
c6::AdjustPlayerLeviedUnitUpgradeDiscountPercent::~AdjustPlayerLeviedUnitUpgradeDiscountPercent() {
    /* XP2 assembly
    0x2437ea0: push   rbx
    0x2437ea1: mov    rbx,rdi
    0x2437ea4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437ea9: mov    rdi,rbx
    0x2437eac: pop    rbx
    0x2437ead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437ea0";
}
// XP2 pending 0x2600af0
c6::AdjustPlayerLeviedUnitUpgradeDiscountPercent::AdjustPlayerLeviedUnitUpgradeDiscountPercent() {
    /* XP2 assembly
    0x2600af0: push   rbx
    0x2600af1: mov    rbx,rdi
    0x2600af4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2600af9: mov    rax,QWORD PTR [rip+0x150ced8]        # 3b0d9d8 <vtable for GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent+0xb2610>
    0x2600b00: add    rax,0x10
    0x2600b04: mov    QWORD PTR [rbx],rax
    0x2600b07: pop    rbx
    0x2600b08: ret
    */
    throw "TODO: reconstruct 0x2600af0";
}
// XP2 pending 0x23d3d40
const char * c6::AdjustPlayerLeviedUnitUpgradeDiscountPercent::GetTypeName() {
    /* XP2 assembly
    0x23d3d40: lea    rax,[rip+0xacf492]        # 2ea31d9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdaa9>
    0x23d3d47: ret
    */
    throw "TODO: reconstruct 0x23d3d40";
}
// XP2 pending 0x23d3d50
void c6::AdjustPlayerLeviedUnitUpgradeDiscountPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3d50: ret
    */
    throw "TODO: reconstruct 0x23d3d50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent
// XP2 pending 0x24325d0
c6::AdjustPlayerUnitUpgradeDiscountPercent::~AdjustPlayerUnitUpgradeDiscountPercent() {
    /* XP2 assembly
    0x24325d0: push   rbx
    0x24325d1: mov    rbx,rdi
    0x24325d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24325d9: mov    rdi,rbx
    0x24325dc: pop    rbx
    0x24325dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24325d0";
}
// XP2 pending 0x24a2780
c6::AdjustPlayerUnitUpgradeDiscountPercent::AdjustPlayerUnitUpgradeDiscountPercent() {
    /* XP2 assembly
    0x24a2780: push   rbx
    0x24a2781: mov    rbx,rdi
    0x24a2784: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a2789: mov    rax,QWORD PTR [rip+0x1675bb8]        # 3b18348 <vtable for GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent+0xd7fe0>
    0x24a2790: add    rax,0x10
    0x24a2794: mov    QWORD PTR [rbx],rax
    0x24a2797: pop    rbx
    0x24a2798: ret
    */
    throw "TODO: reconstruct 0x24a2780";
}
// XP2 pending 0x2351e80
const char * c6::AdjustPlayerUnitUpgradeDiscountPercent::GetTypeName() {
    /* XP2 assembly
    0x2351e80: lea    rax,[rip+0xac144b]        # 2e132d2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1822>
    0x2351e87: ret
    */
    throw "TODO: reconstruct 0x2351e80";
}
// XP2 pending 0x2351e90
void c6::AdjustPlayerUnitUpgradeDiscountPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351e90: ret
    */
    throw "TODO: reconstruct 0x2351e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMaintenanceDiscount
// XP2 pending 0x24332b0
c6::AdjustUnitMaintenanceDiscount::~AdjustUnitMaintenanceDiscount() {
    /* XP2 assembly
    0x24332b0: push   rbx
    0x24332b1: mov    rbx,rdi
    0x24332b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24332b9: mov    rdi,rbx
    0x24332bc: pop    rbx
    0x24332bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24332b0";
}
// XP2 pending 0x24c08c0
c6::AdjustUnitMaintenanceDiscount::AdjustUnitMaintenanceDiscount() {
    /* XP2 assembly
    0x24c08c0: push   rbx
    0x24c08c1: mov    rbx,rdi
    0x24c08c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24c08c9: mov    rax,QWORD PTR [rip+0x164b560]        # 3b0be30 <vtable for GameEffects::Effects::AdjustUnitMaintenanceDiscount+0xc83f8>
    0x24c08d0: add    rax,0x10
    0x24c08d4: mov    QWORD PTR [rbx],rax
    0x24c08d7: pop    rbx
    0x24c08d8: ret
    */
    throw "TODO: reconstruct 0x24c08c0";
}
// XP2 pending 0x2359520
const char * c6::AdjustUnitMaintenanceDiscount::GetTypeName() {
    /* XP2 assembly
    0x2359520: lea    rax,[rip+0xab9eda]        # 2e13401 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1951>
    0x2359527: ret
    */
    throw "TODO: reconstruct 0x2359520";
}
// XP2 pending 0x2359530
void c6::AdjustUnitMaintenanceDiscount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359530: ret
    */
    throw "TODO: reconstruct 0x2359530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWMDMaintenanceModifier
// XP2 pending 0x2436680
c6::AdjustWMDMaintenanceModifier::~AdjustWMDMaintenanceModifier() {
    /* XP2 assembly
    0x2436680: push   rbx
    0x2436681: mov    rbx,rdi
    0x2436684: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436689: mov    rdi,rbx
    0x243668c: pop    rbx
    0x243668d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436680";
}
// XP2 pending 0x25973b0
c6::AdjustWMDMaintenanceModifier::AdjustWMDMaintenanceModifier() {
    /* XP2 assembly
    0x25973b0: push   rbx
    0x25973b1: mov    rbx,rdi
    0x25973b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25973b9: mov    rax,QWORD PTR [rip+0x1574000]        # 3b0b3c0 <vtable for GameEffects::Effects::AdjustWMDMaintenanceModifier+0xb73c8>
    0x25973c0: add    rax,0x10
    0x25973c4: mov    QWORD PTR [rbx],rax
    0x25973c7: pop    rbx
    0x25973c8: ret
    */
    throw "TODO: reconstruct 0x25973b0";
}
// XP2 pending 0x23a9e70
const char * c6::AdjustWMDMaintenanceModifier::GetTypeName() {
    /* XP2 assembly
    0x23a9e70: lea    rax,[rip+0xaf5131]        # 2e9efa8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9878>
    0x23a9e77: ret
    */
    throw "TODO: reconstruct 0x23a9e70";
}
// XP2 pending 0x23a9e80
void c6::AdjustWMDMaintenanceModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9e80: ret
    */
    throw "TODO: reconstruct 0x23a9e80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Gold
// XP2 pending 0x28887b0
int c6::CityGold::GetPurchaseCostByHash(GameCore::YieldTypes ePurchaseYield, GameCore::HashID itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    /* XP2 assembly
    0x28887b0: push   rbp
    0x28887b1: push   r15
    0x28887b3: push   r14
    0x28887b5: push   r13
    0x28887b7: push   r12
    0x28887b9: push   rbx
    0x28887ba: sub    rsp,0x18
    0x28887be: mov    DWORD PTR [rsp+0x14],ecx
    0x28887c2: mov    DWORD PTR [rsp+0x4],esi
    0x28887c6: mov    r12,rdi
    0x28887c9: mov    DWORD PTR [rsp+0x10],edx
    0x28887cd: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x28887d2: mov    r13,rax
    0x28887d5: mov    rdi,r13
    0x28887d8: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x28887dd: mov    rbp,rax
    0x28887e0: mov    rdi,r13
    0x28887e3: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x28887e8: mov    rbx,rax
    0x28887eb: lea    r15,[rsp+0x10]
    0x28887f0: mov    QWORD PTR [rsp+0x8],r15
    0x28887f5: cmp    rbp,rbx
    0x28887f8: je     2888819
    0x28887fa: lea    r14,[rsp+0x8]
    0x28887ff: nop
    0x2888800: mov    rsi,QWORD PTR [rbp+0x0]
    0x2888804: mov    rdi,r14
    0x2888807: call   28891d0 <GameCore::City::Gold::GetPurchaseCostByHash(GameCore::YieldTypes, GameCore::HashID, GameCore::MilitaryFormationTypes) const::$_2::operator()(GameCore::Definition::Building const*) const>
    0x288880c: test   al,al
    0x288880e: jne    2888819
    0x2888810: add    rbp,0x8
    0x2888814: cmp    rbx,rbp
    0x2888817: jne    2888800
    0x2888819: mov    rdi,r13
    0x288881c: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x2888821: cmp    rbp,rax
    0x2888824: je     2888842
    0x2888826: mov    rdi,QWORD PTR [rbp+0x0]
    0x288882a: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x288882f: mov    rdi,r12
    0x2888832: mov    esi,DWORD PTR [rsp+0x4]
    0x2888836: mov    edx,eax
    0x2888838: call   1ebc680 <GameCore::City::Gold::GetBuildingPurchaseCost(GameCore::YieldTypes, GameCore::BuildingTypes) const@plt>
    0x288883d: jmp    288891f
    0x2888842: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2888847: mov    r13,rax
    0x288884a: mov    rdi,r13
    0x288884d: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x2888852: mov    rbp,rax
    0x2888855: mov    rdi,r13
    0x2888858: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x288885d: mov    rbx,rax
    0x2888860: mov    QWORD PTR [rsp+0x8],r15
    0x2888865: cmp    rbp,rbx
    0x2888868: je     2888889
    0x288886a: lea    r14,[rsp+0x8]
    0x288886f: nop
    0x2888870: mov    rsi,QWORD PTR [rbp+0x0]
    0x2888874: mov    rdi,r14
    0x2888877: call   2889200 <GameCore::City::Gold::GetPurchaseCostByHash(GameCore::YieldTypes, GameCore::HashID, GameCore::MilitaryFormationTypes) const::$_3::operator()(GameCore::Definition::Unit const*) const>
    0x288887c: test   al,al
    0x288887e: jne    2888889
    0x2888880: add    rbp,0x8
    0x2888884: cmp    rbx,rbp
    0x2888887: jne    2888870
    0x2888889: mov    rdi,r13
    0x288888c: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x2888891: cmp    rbp,rax
    0x2888894: je     28888b3
    0x2888896: mov    rdi,QWORD PTR [rbp+0x0]
    0x288889a: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x288889f: mov    rdi,r12
    0x28888a2: mov    esi,DWORD PTR [rsp+0x4]
    0x28888a6: mov    edx,eax
    0x28888a8: mov    ecx,DWORD PTR [rsp+0x14]
    0x28888ac: call   1ea3550 <GameCore::City::Gold::GetUnitPurchaseCost(GameCore::YieldTypes, GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x28888b1: jmp    288891f
    0x28888b3: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x28888b8: mov    r14,rax
    0x28888bb: mov    rdi,r14
    0x28888be: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x28888c3: mov    rbx,rax
    0x28888c6: mov    rdi,r14
    0x28888c9: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x28888ce: mov    rbp,rax
    0x28888d1: mov    QWORD PTR [rsp+0x8],r15
    0x28888d6: cmp    rbx,rbp
    0x28888d9: je     28888f8
    0x28888db: lea    r13,[rsp+0x8]
    0x28888e0: mov    rsi,QWORD PTR [rbx]
    0x28888e3: mov    rdi,r13
    0x28888e6: call   2889230 <GameCore::City::Gold::GetPurchaseCostByHash(GameCore::YieldTypes, GameCore::HashID, GameCore::MilitaryFormationTypes) const::$_4::operator()(GameCore::Definition::District const*) const>
    0x28888eb: test   al,al
    0x28888ed: jne    28888f8
    0x28888ef: add    rbx,0x8
    0x28888f3: cmp    rbp,rbx
    0x28888f6: jne    28888e0
    0x28888f8: mov    rdi,r14
    0x28888fb: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x2888900: cmp    rbx,rax
    0x2888903: je     288891d
    0x2888905: mov    rdi,QWORD PTR [rbx]
    0x2888908: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x288890d: mov    rdi,r12
    0x2888910: mov    esi,DWORD PTR [rsp+0x4]
    0x2888914: mov    edx,eax
    0x2888916: call   1ed9af0 <GameCore::City::Gold::GetDistrictPurchaseCost(GameCore::YieldTypes, GameCore::DistrictTypes) const@plt>
    0x288891b: jmp    288891f
    0x288891d: xor    eax,eax
    0x288891f: add    rsp,0x18
    0x2888923: pop    rbx
    0x2888924: pop    r12
    0x2888926: pop    r13
    0x2888928: pop    r14
    0x288892a: pop    r15
    0x288892c: pop    rbp
    0x288892d: ret
    */
    throw "TODO: reconstruct 0x28887b0";
}
// XP2 pending 0x2888360
bool c6::CityGold::IsUnitFaithPurchaseEnabled(GameCore::HashID itemHash) const {
    /* XP2 assembly
    0x2888360: push   r15
    0x2888362: push   r14
    0x2888364: push   r13
    0x2888366: push   r12
    0x2888368: push   rbx
    0x2888369: sub    rsp,0x10
    0x288836d: mov    r14,rdi
    0x2888370: mov    DWORD PTR [rsp],esi
    0x2888373: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2888378: mov    r15,rax
    0x288837b: mov    rdi,r15
    0x288837e: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x2888383: mov    rbx,rax
    0x2888386: mov    rdi,r15
    0x2888389: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x288838e: mov    r12,rax
    0x2888391: mov    rax,rsp
    0x2888394: mov    QWORD PTR [rsp+0x8],rax
    0x2888399: cmp    rbx,r12
    0x288839c: je     28883c8
    0x288839e: lea    r13,[rsp+0x8]
    0x28883a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28883b0: mov    rsi,QWORD PTR [rbx]
    0x28883b3: mov    rdi,r13
    0x28883b6: call   28891a0 <GameCore::City::Gold::IsUnitFaithPurchaseEnabled(GameCore::HashID) const::$_1::operator()(GameCore::Definition::Unit const*) const>
    0x28883bb: test   al,al
    0x28883bd: jne    28883c8
    0x28883bf: add    rbx,0x8
    0x28883c3: cmp    r12,rbx
    0x28883c6: jne    28883b0
    0x28883c8: mov    rdi,r15
    0x28883cb: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x28883d0: cmp    rbx,rax
    0x28883d3: je     28883f3
    0x28883d5: add    r14,0x38
    0x28883d9: mov    rdi,QWORD PTR [rbx]
    0x28883dc: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x28883e1: mov    esi,eax
    0x28883e3: mov    rdi,r14
    0x28883e6: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x28883eb: cmp    DWORD PTR [rax],0x0
    0x28883ee: setg   al
    0x28883f1: jmp    28883f5
    0x28883f3: xor    eax,eax
    0x28883f5: add    rsp,0x10
    0x28883f9: pop    rbx
    0x28883fa: pop    r12
    0x28883fc: pop    r13
    0x28883fe: pop    r14
    0x2888400: pop    r15
    0x2888402: ret
    */
    throw "TODO: reconstruct 0x2888360";
}
// XP2 pending 0x28882b0
bool c6::CityGold::IsBuildingFaithPurchaseEnabled(GameCore::HashID itemHash) const {
    /* XP2 assembly
    0x28882b0: push   r15
    0x28882b2: push   r14
    0x28882b4: push   r13
    0x28882b6: push   r12
    0x28882b8: push   rbx
    0x28882b9: sub    rsp,0x10
    0x28882bd: mov    r14,rdi
    0x28882c0: mov    DWORD PTR [rsp],esi
    0x28882c3: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x28882c8: mov    r15,rax
    0x28882cb: mov    rdi,r15
    0x28882ce: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x28882d3: mov    rbx,rax
    0x28882d6: mov    rdi,r15
    0x28882d9: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x28882de: mov    r12,rax
    0x28882e1: mov    rax,rsp
    0x28882e4: mov    QWORD PTR [rsp+0x8],rax
    0x28882e9: cmp    rbx,r12
    0x28882ec: je     2888318
    0x28882ee: lea    r13,[rsp+0x8]
    0x28882f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2888300: mov    rsi,QWORD PTR [rbx]
    0x2888303: mov    rdi,r13
    0x2888306: call   2889170 <GameCore::City::Gold::IsBuildingFaithPurchaseEnabled(GameCore::HashID) const::$_0::operator()(GameCore::Definition::Building const*) const>
    0x288830b: test   al,al
    0x288830d: jne    2888318
    0x288830f: add    rbx,0x8
    0x2888313: cmp    r12,rbx
    0x2888316: jne    2888300
    0x2888318: mov    rdi,r15
    0x288831b: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x2888320: cmp    rbx,rax
    0x2888323: je     2888343
    0x2888325: add    r14,0x50
    0x2888329: mov    rdi,QWORD PTR [rbx]
    0x288832c: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x2888331: mov    esi,eax
    0x2888333: mov    rdi,r14
    0x2888336: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x288833b: cmp    DWORD PTR [rax],0x0
    0x288833e: setg   al
    0x2888341: jmp    2888345
    0x2888343: xor    eax,eax
    0x2888345: add    rsp,0x10
    0x2888349: pop    rbx
    0x288834a: pop    r12
    0x288834c: pop    r13
    0x288834e: pop    r14
    0x2888350: pop    r15
    0x2888352: ret
    */
    throw "TODO: reconstruct 0x28882b0";
}
// XP2 pending 0x2888fc0
bool c6::CityGold::CanPlaceUnitByHash(GameCore::HashID hID) const {
    /* XP2 assembly
    0x2888fc0: push   r15
    0x2888fc2: push   r14
    0x2888fc4: push   r13
    0x2888fc6: push   r12
    0x2888fc8: push   rbx
    0x2888fc9: sub    rsp,0x10
    0x2888fcd: mov    r14,rdi
    0x2888fd0: mov    DWORD PTR [rsp],esi
    0x2888fd3: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2888fd8: mov    r15,rax
    0x2888fdb: mov    rdi,r15
    0x2888fde: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x2888fe3: mov    rbx,rax
    0x2888fe6: mov    rdi,r15
    0x2888fe9: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x2888fee: mov    r12,rax
    0x2888ff1: mov    rax,rsp
    0x2888ff4: mov    QWORD PTR [rsp+0x8],rax
    0x2888ff9: cmp    rbx,r12
    0x2888ffc: je     2889028
    0x2888ffe: lea    r13,[rsp+0x8]
    0x2889003: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2889010: mov    rsi,QWORD PTR [rbx]
    0x2889013: mov    rdi,r13
    0x2889016: call   2889380 <GameCore::City::Gold::CanPlaceUnitByHash(GameCore::HashID) const::$_6::operator()(GameCore::Definition::Unit const*) const>
    0x288901b: test   al,al
    0x288901d: jne    2889028
    0x288901f: add    rbx,0x8
    0x2889023: cmp    r12,rbx
    0x2889026: jne    2889010
    0x2889028: mov    rdi,r15
    0x288902b: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x2889030: cmp    rbx,rax
    0x2889033: je     2889049
    0x2889035: mov    rdi,QWORD PTR [rbx]
    0x2889038: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x288903d: mov    rdi,r14
    0x2889040: mov    esi,eax
    0x2889042: call   1e16760 <GameCore::City::Gold::CanPlaceUnit(GameCore::UnitTypes) const@plt>
    0x2889047: jmp    288904b
    0x2889049: xor    eax,eax
    0x288904b: add    rsp,0x10
    0x288904f: pop    rbx
    0x2889050: pop    r12
    0x2889052: pop    r13
    0x2889054: pop    r14
    0x2889056: pop    r15
    0x2889058: ret
    */
    throw "TODO: reconstruct 0x2888fc0";
}
// XP2 pending 0x28890c0
AutoVariableString c6::CityGold::toString() const {
    /* XP2 assembly
    0x28890c0: push   r14
    0x28890c2: push   rbx
    0x28890c3: push   rax
    0x28890c4: mov    r14,rsi
    0x28890c7: mov    rbx,rdi
    0x28890ca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28890cf: mov    esi,0x20
    0x28890d4: mov    rdi,rbx
    0x28890d7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28890dc: mov    edx,DWORD PTR [r14+0x98]
    0x28890e3: lea    rsi,[rip+0x699689]        # 2f22773 <typeinfo name for GameCore::City::Gold::GetPurchasablePlots() const::$_5+0x33>
    0x28890ea: xor    eax,eax
    0x28890ec: mov    rdi,rbx
    0x28890ef: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28890f4: mov    rax,rbx
    0x28890f7: add    rsp,0x8
    0x28890fb: pop    rbx
    0x28890fc: pop    r14
    0x28890fe: ret
    0x28890ff: mov    r14,rax
    0x2889102: mov    rdi,rbx
    0x2889105: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x288910a: mov    rdi,r14
    0x288910d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28890c0";
}
#endif // XP2 scaffold
