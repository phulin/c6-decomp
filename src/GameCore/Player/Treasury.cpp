#include "GameCore/Player/Treasury.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace Simulation {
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

Int CityIncome(const GameCore::City::Gold& city) {
    return city.rates ? city.rates->GetYield(city.rates->rules.defs.types.gold) : city.yield_q8;
}

}  // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x2b9c870
Simulation::Int Gold::GetSiphonedGold() const noexcept {
    return siphoned_gold;
}

// Linux XP2 RVA 0x2b9c880
void Gold::ChangeSiphonedGold(Simulation::Int delta) noexcept {
    siphoned_gold = Simulation::Add(siphoned_gold, delta);
}

} // namespace GameCore::City

namespace GameCore::Player {

// Linux XP2 RVA 0x2b99570
Treasury::Treasury(Simulation::Int player_id) noexcept : player_id_(player_id) {}

// Linux XP2 RVA 0x2b9c7f0
Simulation::Int Treasury::GetPlayer() const noexcept {
    return player_id_;
}

// Linux XP2 RVA 0x2b99af0
void Treasury::Initialize(Simulation::Int player_id, bool participant) {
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
void Treasury::ChangeGoldDispersalForImprovement(Simulation::Int type, Simulation::Int delta_q8) {
    auto& amount = dispersal_gold_q8[type];
    amount = Simulation::Add(amount, delta_q8);
}

// Linux XP2 RVA 0x20a8db0
Simulation::Int Treasury::GetMaintDiscountPerUnit() const noexcept {
    return maintenance_discount_per_unit;
}

// Linux XP2 RVA 0x243b960
void Treasury::SetMaintDiscountPerUnit(Simulation::Int value) noexcept {
    maintenance_discount_per_unit = value;
}

// Linux XP2 RVA 0x2422c10
void Treasury::ChangeMaintDiscountPerUnit(Simulation::Int delta) noexcept {
    SetMaintDiscountPerUnit(Simulation::Add(maintenance_discount_per_unit, delta));
}

// Linux XP2 RVA 0x2b9cdc0
Simulation::Int Treasury::GetMaintDiscountPerWMDModifier() const noexcept {
    return wmd_maintenance_modifier;
}

// Linux XP2 RVA 0x24290c0
void Treasury::ChangeMaintDiscountPerWMDModifier(Simulation::Int delta) noexcept {
    wmd_maintenance_modifier = Simulation::Add(wmd_maintenance_modifier, delta);
}

// Linux XP2 RVA 0x2bf5460
Simulation::Int Treasury::GetUnitUpgradeDiscountPercent() const noexcept {
    return upgrade_discount_;
}

// Linux XP2 RVA 0x243b490
void Treasury::SetUnitUpgradeDiscountPercent(Simulation::Int value) noexcept {
    upgrade_discount_ = value;
}

// Linux XP2 RVA 0x2421c20
void Treasury::ChangeUnitUpgradeDiscountPercent(Simulation::Int delta) noexcept {
    SetUnitUpgradeDiscountPercent(Simulation::Add(upgrade_discount_, delta));
}

// Linux XP2 RVA 0x2bf5480
Simulation::Int Treasury::GetLeviedUnitUpgradeDiscountPercent() const noexcept {
    return levied_upgrade_discount_;
}

// Linux XP2 RVA 0x243ce10
void Treasury::SetLeviedUnitUpgradeDiscountPercent(Simulation::Int value) noexcept {
    levied_upgrade_discount_ = value;
}

// Linux XP2 RVA 0x242c520
void Treasury::ChangeLeviedUnitUpgradeDiscountPercent(Simulation::Int delta) noexcept {
    SetLeviedUnitUpgradeDiscountPercent(Simulation::Add(levied_upgrade_discount_, delta));
}

// Linux XP2 RVA 0x206f700
Simulation::Int Treasury::GetGoldBalance() const noexcept {
    return balance_q8_;
}

// Linux XP2 RVA 0x2b9a3a0
void Treasury::SetGoldBalance(Simulation::Int balance_q8) {
    if (balance_q8 == balance_q8_) return;
    balance_q8_ = balance_q8;
    if (gold_report) gold_report(player_id_);
    if (gold_signal) gold_signal(player_id_, balance_q8_ >> 8);
}

// Linux XP2 RVA 0x2b9a240
void Treasury::ChangeGoldBalance(Simulation::Int delta_q8) {
    SetGoldBalance(Simulation::Saturate(Simulation::Wide{balance_q8_} + delta_q8));
}

// Linux XP2 RVA 0x2b9ad80
void Treasury::MultiplyGoldBalance(Simulation::Int percent_q8) {
    SetGoldBalance(Simulation::Saturate(Simulation::Percentage(balance_q8_, Simulation::Add(Simulation::full_percent, percent_q8))));
}

// Common comparison for the four city lookups in purchase.cpp.
bool Treasury::CanAfford(std::optional<Simulation::Int> city_quote) const noexcept {
    return city_quote && *city_quote <= (balance_q8_ >> 8);
}

// Linux XP2 RVA 0x2b3d410
Simulation::Int Treasury::GetGoldRateChange() const noexcept {
    return rate_q8_;
}

// Linux XP2 RVA 0x2b35590
void Treasury::ChangeGoldRateChange(Simulation::Int delta_q8) {
    SetGoldRateChange(Simulation::Add(GetGoldRateChange(), delta_q8));
}

// Linux XP2 RVA 0x2b9ac30
void Treasury::SetGoldRateChange(Simulation::Int rate_q8) {
    if (rate_q8 == GetGoldRateChange()) return;
    rate_q8_ = rate_q8;
    if (gold_report) gold_report(player_id_);
    if (gold_signal) gold_signal(player_id_, balance_q8_ >> 8);
}

// Linux XP2 RVA 0x2b9c960
Simulation::Int Treasury::GetGoldInterestPercent() const noexcept {
    return interest_percent_q8_;
}

// Linux XP2 RVA 0x2b9ad00
void Treasury::ChangeGoldInterestPercent(Simulation::Int delta_q8) noexcept {
    interest_percent_q8_ = std::max<Simulation::Int>(0, Simulation::Add(interest_percent_q8_, delta_q8));
}

// Linux XP2 RVA 0x20a8d60
Simulation::Int Treasury::GetLastIncome() const noexcept {
    return income_q8_;
}

// Linux XP2 RVA 0x206f350
Simulation::Int Treasury::GetLastIncomeExcludingTrade() const noexcept {
    return excluding_trade_q8_;
}

// Linux XP2 RVA 0x271a2d0
Simulation::Int Treasury::GetBankruptcyAmenities() const noexcept {
    return bankruptcy_amenities_;
}

// Linux XP2 RVA 0x2b9b140
void Treasury::ChangeGoldDiplomaticDeal(Simulation::GoldDealKey key, bool add, const Simulation::TreasuryInputs& inputs) {
    if (add) {
        deals_.push_back(key);
    } else {
        std::erase(deals_, key);
    }
    CalculateGoldYieldExcludingTrade(inputs);
}

// Linux XP2 RVA 0x2b99e90
Simulation::Int Treasury::GetGoldYield(const Simulation::TreasuryInputs& inputs) const {
    return CalculateGoldYield(inputs).Value();
}

// Linux XP2 RVA 0x2b9a450
Simulation::GameAttribute Treasury::CalculateGoldYield(const Simulation::TreasuryInputs& inputs) const {
    Simulation::GameAttribute result;
    if (inputs.in_anarchy) return result;
    auto& base = result.base.total_q8;
    for (const auto& city : inputs.cities) {
        base = Simulation::Add(base, Simulation::CityIncome(city));
    }
    if (inputs.park_gold_per_tourism > 0) {
        Simulation::Int parks = 0;
        for (const auto& city : inputs.cities) {
            const auto amount = Simulation::Wide{city.park_tourism} * inputs.park_gold_per_tourism;
            parks = Simulation::Add(parks, static_cast<Simulation::Int>(amount));
        }
        base = Simulation::Add(base, Simulation::WholeToQ8(parks));
    }
    base = Simulation::Add(base, inputs.beliefs_q8);
    base = Simulation::Add(base, inputs.tokens_q8);
    base = Simulation::Add(base, inputs.tributaries_q8);
    for (const auto& key : deals_) {
        const auto item = inputs.deal_items.find(key);
        if (item != inputs.deal_items.end() && item->second.to_player == player_id_) {
            base = Simulation::Add(base, Simulation::WholeToQ8(item->second.gold));
        }
    }
    base = Simulation::Add(base, Simulation::WholeToQ8(inputs.delegations));
    base = Simulation::Add(base, Simulation::WholeToQ8(inputs.embassies));
    if (inputs.monopolies > 0) {
        base = Simulation::Add(base, Simulation::WholeToQ8(inputs.monopolies));
    }
    if (interest_percent_q8_ > 0) {
        const auto interest = static_cast<Simulation::Int>(Simulation::Percentage(balance_q8_, interest_percent_q8_));
        base = Simulation::Add(base, std::min(interest, 1000 * Simulation::scale));
    }
    base = Simulation::Add(base, rate_q8_);

    result.modifier.total_q8 = Simulation::Add(inputs.tributaries_percent_q8, inputs.great_people_percent_q8);
    return result;
}

// Linux XP2 RVA 0x2b9a0c0
Simulation::Int Treasury::CalculateGoldYieldExcludingTrade(const Simulation::TreasuryInputs& inputs) {
    excluding_trade_q8_ = GetGoldYield(inputs);
    for (const auto& key : deals_) {
        const auto item = inputs.deal_items.find(key);
        if (item == inputs.deal_items.end()) {
            continue;
        }
        const auto& deal = item->second;
        const auto amount = Simulation::WholeToQ8(deal.gold);
        if (deal.to_player == player_id_) {
            excluding_trade_q8_ = Simulation::Subtract(excluding_trade_q8_, amount);
        } else if (deal.from_player == player_id_) {
            excluding_trade_q8_ = Simulation::Add(excluding_trade_q8_, amount);
        }
    }
    return excluding_trade_q8_;
}

} // namespace GameCore::Player

namespace Simulation {

namespace {
using Source = MaintenanceStep::Source;

Int CountedCost(Int cost, Int count) {
    return WholeToQ8(static_cast<Int>(Wide{cost} * count));
}

Int BarrierUpkeep(const GameCore::City::Gold& city, const BuildingUpkeep& def) {
    if (!city.climate || !city.climate->map)
        throw std::invalid_argument("flood barrier upkeep requires a climate map");
    return city.climate->GetFloodBarrierCostMultiplier(*city.climate->map, city.record->key,
                                                       def.per_tile, def.per_sea_level);
}
}  // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x2868500
Simulation::Int Gold::GetBuildingMaintenance(Simulation::Int type) const {
    if (static_cast<std::size_t>(type) >= buildings.size() || !record ||
        !record->buildings.HasBuilding(type) || record->buildings.IsPillaged(type)) return 0;
    const auto& def = buildings[type];
    return def.per_tile > 0 && def.per_sea_level > 0 ? Simulation::BarrierUpkeep(*this, def) : def.cost;
}

} // namespace GameCore::City

namespace GameCore::Player {

// Linux XP2 RVA 0x2b9b6d0
Simulation::Int Treasury::CalculateMaintenanceFromCities(std::span<const GameCore::City::Gold> cities, Simulation::MaintenanceSteps* steps) {
    if (steps) steps->clear();
    Simulation::Int total = 0;
    for (std::size_t i = 0; i < cities.size(); ++i) {
        const auto& city = cities[i];
        Simulation::Int amount = 0;
        if (city.record) {
            for (std::size_t type = 0; type < city.buildings.size(); ++type)
                amount = Simulation::Add(amount, Simulation::WholeToQ8(city.GetBuildingMaintenance(static_cast<Simulation::Int>(type))));
        } else {
            for (const auto cost : city.building_costs) amount = Simulation::Add(amount, Simulation::WholeToQ8(cost));
        }
        const auto* live = city.district_state;
        Simulation::PlotYield::CityState view{};
        if (live) {
            for (const auto* district : live->districts)
                view.districts.push_back(district ? &district->state : nullptr);
        }
        for (std::size_t type = 0; type < city.districts.size(); ++type) {
            const auto& district = city.districts[type];
            const auto index = static_cast<Simulation::Int>(type);
            if (live ? view.HasDistrict(live->world.defs, index, true, false) && !live->AreAllPillaged(index)
                     : district.present && !district.all_pillaged)
                amount = Simulation::Add(amount, Simulation::WholeToQ8(district.cost));
        }
        total = Simulation::Add(total, amount);
        if (steps && amount) steps->push_back({Simulation::Source::city, amount, static_cast<Simulation::Int>(i)});
    }
    return total;
}

// Linux XP2 RVA 0x2b9b940
Simulation::Int Treasury::CalculateUnitMaintenance(std::span<const Simulation::UnitUpkeep> units, Simulation::MaintenanceSteps* steps,
                                       const Stats* stats) const {
    if (steps) steps->clear();
    Simulation::Int total = 0;
    const auto discount = GetMaintDiscountPerUnit();
    for (std::size_t i = 0; i < units.size(); ++i) {
        const auto& unit = units[i];
        if (unit.cost <= 0) continue;
        const auto charge = [&](Simulation::Int cost, Simulation::Int formation, Simulation::Int count) {
            if (cost <= discount) return;
            const auto type = static_cast<Simulation::Int>(i);
            if (stats) count = stats->GetNumUnitsOfType(type, formation, false, false);
            const auto amount = Simulation::CountedCost(Simulation::Subtract(cost, discount), count);
            total = Simulation::Add(total, amount);
            if (steps && amount)
                steps->push_back({Simulation::Source::unit, amount, type, cost, discount, count, formation});
        };
        charge(unit.cost, 0, unit.singles);
        charge(Simulation::FormationCost(unit.cost, 384), 1, unit.corps);
        charge(Simulation::FormationCost(unit.cost, 512), 2, unit.armies);
    }
    return total;
}

// Linux XP2 RVA 0x2b9bc60
Simulation::Int Treasury::CalculateWMDMaintenance(std::span<const Simulation::WmdUpkeep> wmds, Simulation::MaintenanceSteps* steps) const {
    if (steps) steps->clear();
    const auto modifier = GetMaintDiscountPerWMDModifier();
    const auto factor = modifier > 0 ? Simulation::WholeToQ8(modifier) / 100 : Simulation::scale;
    Simulation::Int total = 0;
    for (std::size_t i = 0; i < wmds.size(); ++i) {
        const auto& type = wmds[i];
        if (type.cost <= 0) continue;
        const auto cost = Simulation::CountedCost(type.cost, type.count);
        const auto amount = static_cast<Simulation::Int>((Simulation::Wide{cost} * factor) >> 8);
        total = Simulation::Add(total, amount);
        if (steps && amount) steps->push_back({Simulation::Source::wmd, amount, static_cast<Simulation::Int>(i)});
    }
    return total;
}

// Linux XP2 RVA 0x2b9be00
Simulation::Int Treasury::CalculateBuildingMaintenance(std::span<const Simulation::BuildingUpkeep> buildings,
    const Stats& stats, std::span<const GameCore::City::Gold> cities, Simulation::MaintenanceSteps* steps) const {
    if (steps) steps->clear();
    Simulation::Int total = 0;
    for (std::size_t i = 0; i < buildings.size(); ++i) {
        const auto& def = buildings[i];
        const auto type = static_cast<Simulation::Int>(i);
        Simulation::Int cost = def.cost, count = 0, amount = 0;
        if (def.per_tile > 0 && def.per_sea_level > 0) {
            for (const auto& city : cities) {
                if (!city.record) throw std::invalid_argument("flood barrier query requires city records");
                const auto& state = city.record->buildings;
                if (!state.HasBuilding(type) || state.IsPillaged(type)) continue;
                amount = Simulation::Add(amount, Simulation::WholeToQ8(Simulation::BarrierUpkeep(city, def)));
                ++count;
            }
            if (amount <= 0) continue;
            cost = 1;
        } else {
            if (cost <= 0) continue;
            count = stats.GetNumBuildingsOfType(type);
            amount = Simulation::CountedCost(cost, count);
        }
        total = Simulation::Add(total, amount);
        if (steps && amount) steps->push_back({Simulation::Source::building, amount, type, cost, 0, count});
    }
    return total;
}

// Linux XP2 RVA 0x2b9c120
Simulation::Int Treasury::GetBuildingMaintenance(std::span<const Simulation::BuildingUpkeep> buildings, const Stats& stats,
                                     std::span<const GameCore::City::Gold> cities) const {
    return CalculateBuildingMaintenance(buildings, stats, cities) >> 8;
}

// Linux XP2 RVA 0x2b9c180
Simulation::Int Treasury::CalculateDistrictMaintenance(std::span<const Simulation::Int> costs, const Simulation::Score::Player& player,
                                           Simulation::MaintenanceSteps* steps) const {
    if (steps) steps->clear();
    Simulation::Int total = 0;
    for (std::size_t i = 0; i < costs.size(); ++i) {
        if (costs[i] <= 0) continue;
        const auto type = static_cast<Simulation::Int>(i);
        const auto count = player.GetNumDistrictsOfType(type, false, false, false);
        const auto amount = Simulation::CountedCost(costs[i], count);
        total = Simulation::Add(total, amount);
        if (steps && amount) steps->push_back({Simulation::Source::district, amount, type, costs[i], 0, count});
    }
    return total;
}

// Linux XP2 RVA 0x2b9c2b0
Simulation::Int Treasury::GetDistrictMaintenance(std::span<const Simulation::Int> costs, const Simulation::Score::Player& player) const {
    return CalculateDistrictMaintenance(costs, player) >> 8;
}

// Linux XP2 RVA 0x2b9c310
Simulation::Int Treasury::GetUnitMaintenance(std::span<const Simulation::UnitUpkeep> units, const Stats* stats) const {
    return CalculateUnitMaintenance(units, nullptr, stats) >> 8;
}

// Linux XP2 RVA 0x2b9c370
Simulation::Int Treasury::GetWMDMaintenance(std::span<const Simulation::WmdUpkeep> wmds) const {
    return CalculateWMDMaintenance(wmds) >> 8;
}

// Linux XP2 RVA 0x2b9b400
Simulation::GameAttribute Treasury::CalculateTotalMaintenance(const Simulation::TreasuryInputs& inputs, Simulation::MaintenanceSteps* steps) const {
    if (steps) steps->clear();
    Simulation::GameAttribute result;
    auto& base = result.base.total_q8;
    const auto add = [&](Simulation::Source source, Simulation::Int amount) {
        base = Simulation::Add(base, amount);
        if (steps && amount) steps->push_back({source, amount});
    };
    // XP2 requests untracked subtotals for the first three sources.
    add(Simulation::Source::cities, CalculateMaintenanceFromCities(inputs.cities));
    add(Simulation::Source::units, CalculateUnitMaintenance(inputs.units, nullptr, inputs.stats));
    add(Simulation::Source::wmds, CalculateWMDMaintenance(inputs.wmds));
    Simulation::MaintenanceSteps details;
    Simulation::Int outgoing = 0;
    for (const auto& key : deals_) {
        const auto item = inputs.deal_items.find(key);
        if (item == inputs.deal_items.end() || item->second.from_player != player_id_) continue;
        const auto& deal = item->second;
        const auto amount = Simulation::WholeToQ8(deal.gold);
        outgoing = Simulation::Add(outgoing, amount);
        if (steps && amount) {
            const auto left = Simulation::Add(Simulation::Subtract(deal.duration, inputs.current_turn), deal.enacted_turn);
            details.push_back({.source = Simulation::Source::deal, .amount_q8 = amount, .index = deal.to_player,
                               .deal = key, .turns_left = left});
        }
    }
    add(Simulation::Source::deals, outgoing);
    if (steps && outgoing) steps->back().details = std::move(details);
    return result;
}

// Linux XP2 RVA 0x2b9a070
Simulation::Int Treasury::GetTotalMaintenance(const Simulation::TreasuryInputs& inputs) const {
    return CalculateTotalMaintenance(inputs).Value();
}

// Linux XP2 RVA 0x2b99ee0
Simulation::Int Treasury::ApplySiphonLosses(std::span<GameCore::City::Gold> cities) {
    Simulation::Int losses = 0;
    for (auto& city : cities) {
        if (const auto pending = city.GetSiphonedGold(); pending > 0) {
            const auto amount = std::min(pending, Simulation::CityIncome(city) >> 8);
            losses = Simulation::Add(losses, Simulation::WholeToQ8(amount));
            city.ChangeSiphonedGold(Simulation::Subtract(0, amount));
        }
    }
    return losses;
}

} // namespace GameCore::Player

namespace Simulation {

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

}

namespace GameCore::Player {

// Convenience query for a resolved roster, sharing the two independent minima.
std::uint32_t Treasury::SelectUnitToDisband(std::span<const Simulation::DisbandCandidate> units) const {
    Simulation::DisbandSelection selected;
    for (const auto& unit : units) {
        if (unit.cost > 0 && unit.cost > GetMaintDiscountPerUnit()) selected.Consider(unit);
    }
    return selected.id;
}

// Linux XP2 RVA 0x2b9ae00
void Treasury::DisbandUnit(GameCore::Unit::Manager& manager, std::span<const Simulation::UnitUpkeep> definitions) const {
    auto& player = manager.world.grants.players.at(GetPlayer());
    Simulation::DisbandSelection selected;
    for (const auto& [id, unit] : player.units) {
        const auto type = unit.GetType();
        if (static_cast<std::size_t>(type) >= definitions.size())
            throw std::out_of_range("missing unit upkeep definition");
        const Simulation::Int cost = definitions[type].cost;
        if (cost <= 0 || cost <= GetMaintDiscountPerUnit()) continue;
        const auto children = manager.pairings.GetNumChildren(Simulation::UnitLifetime::GetComponentID(unit));
        selected.Consider({id, cost, static_cast<Simulation::Int>(children), static_cast<Simulation::Int>(unit.promotions.size())});
    }
    if (!selected.id) return;
    auto* unit = player.FindByID(selected.id);
    if (!unit) return;
    const auto location = unit->operations.location;
    manager.Kill(unit, true, -1);
    if (notify) notify({Simulation::TreasuryNotice::Type::disband, unit->owner, location, unit->GetType()});
}

// Linux XP2 RVA 0x2b9a280
Simulation::Int Treasury::ApplyBankruptcyPenalties(const std::function<void()>& disband) {
    const auto balance = balance_q8_ >> 8;
    if (balance >= 0) return 0;
    const auto& rules = bankruptcy_rules;
    if (balance <= rules.amenity_line) {
        bankruptcy_amenities_ = 1;
        const auto extra = Simulation::SubsequentPenalties(balance, rules.amenity_line, rules.amenity_interval);
        bankruptcy_amenities_ = Simulation::Add(bankruptcy_amenities_, extra);
    }
    Simulation::Int attempts = 0;
    if (balance <= rules.disband_line) {
        const auto extra = Simulation::SubsequentPenalties(balance, rules.disband_line, rules.disband_interval);
        if (extra >= 0) {
            attempts = Simulation::Add(extra, 1);
            if (disband) {
                for (Simulation::Int i = 0; i < attempts; ++i) disband();
            }
        }
    }
    if (notify) notify({Simulation::TreasuryNotice::Type::bankruptcy, GetPlayer()});
    return attempts;
}

// Linux XP2 RVA 0x2b99d30
Simulation::Int Treasury::DoTaxForGold(const Simulation::TreasuryInputs& inputs, const std::function<void()>& disband) {
    if (!inputs.gold_enabled) {
        return 0;
    }
    income_q8_ = GetGoldYield(inputs);
    income_q8_ = Simulation::Subtract(income_q8_, ApplySiphonLosses(inputs.cities));
    income_q8_ = Simulation::Subtract(income_q8_, GetTotalMaintenance(inputs));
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

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234dc40
bool AdjustMultiplyTreasury::Initialize(std::optional<Simulation::Int> amount_q8) {
    percent_q8 = Simulation::WholeToQ8(amount_q8.value_or(0) >> 8);
    return true;
}

// Linux XP2 RVA 0x234dcd0
bool AdjustMultiplyTreasury::Apply(GameCore::Player::Treasury& treasury) const {
    treasury.MultiplyGoldBalance(percent_q8);
    return false;
}

// Linux XP2 RVA 0x234dd10
bool AdjustMultiplyTreasury::Remove(GameCore::Player::Treasury&) const {
    return false;
}

// Linux XP2 RVA 0x234dd20
bool AdjustMultiplyTreasury::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x234eaa0
bool AdjustPlayerGoldInterestPercent::Initialize(std::optional<Simulation::Int> amount_q8) {
    percent_q8 = amount_q8.value_or(0);
    return true;
}

// Linux XP2 RVA 0x234eb30
bool AdjustPlayerGoldInterestPercent::Apply(GameCore::Player::Treasury& treasury) const {
    treasury.ChangeGoldInterestPercent(percent_q8);
    return true;
}

// Linux XP2 RVA 0x234eb70
bool AdjustPlayerGoldInterestPercent::Remove(GameCore::Player::Treasury& treasury) const {
    treasury.ChangeGoldInterestPercent(Simulation::Subtract(0, percent_q8));
    return true;
}

// Linux XP2 RVA 0x234cd40
bool AdjustGoldDispersal::Initialize(Simulation::Int type, std::optional<Simulation::Int> amount_q8) {
    improvement = type;
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x234ce00
bool AdjustGoldDispersal::Apply(GameCore::Player::Treasury& treasury) const {
    if (improvement != -1) treasury.ChangeGoldDispersalForImprovement(improvement, Simulation::WholeToQ8(amount));
    return true;
}

// Linux XP2 RVA 0x234ce50
bool AdjustGoldDispersal::Remove(GameCore::Player::Treasury& treasury) const {
    if (improvement != -1)
        treasury.ChangeGoldDispersalForImprovement(improvement, Simulation::WholeToQ8(Simulation::Subtract(0, amount)));
    return true;
}

// Linux XP2 RVA 0x2359540
bool AdjustUnitMaintenanceDiscount::Initialize(std::optional<Simulation::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23595c0
bool AdjustUnitMaintenanceDiscount::Apply(GameCore::Player::Treasury& treasury) const {
    treasury.ChangeMaintDiscountPerUnit(amount);
    return true;
}

// Linux XP2 RVA 0x23595e0
bool AdjustUnitMaintenanceDiscount::Remove(GameCore::Player::Treasury& treasury) const {
    treasury.ChangeMaintDiscountPerUnit(Simulation::Subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x23a9e90
bool AdjustWMDMaintenanceModifier::Initialize(std::optional<Simulation::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a9f10
bool AdjustWMDMaintenanceModifier::Apply(GameCore::Player::Treasury& treasury) const {
    treasury.ChangeMaintDiscountPerWMDModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a9f30
bool AdjustWMDMaintenanceModifier::Remove(GameCore::Player::Treasury& treasury) const {
    treasury.ChangeMaintDiscountPerWMDModifier(Simulation::Subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2351ea0
bool AdjustPlayerUnitUpgradeDiscountPercent::Initialize(std::optional<Simulation::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2351f20
bool AdjustPlayerUnitUpgradeDiscountPercent::Apply(GameCore::Player::Treasury& treasury) const {
    treasury.ChangeUnitUpgradeDiscountPercent(amount);
    return true;
}

// Linux XP2 RVA 0x2351f40
bool AdjustPlayerUnitUpgradeDiscountPercent::Remove(GameCore::Player::Treasury& treasury) const {
    treasury.ChangeUnitUpgradeDiscountPercent(Simulation::Subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d3d60
bool AdjustPlayerLeviedUnitUpgradeDiscountPercent::Initialize(std::optional<Simulation::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d3de0
bool AdjustPlayerLeviedUnitUpgradeDiscountPercent::Apply(GameCore::Player::Treasury& treasury) const {
    treasury.ChangeLeviedUnitUpgradeDiscountPercent(amount);
    return true;
}

// Linux XP2 RVA 0x23d3e00
bool AdjustPlayerLeviedUnitUpgradeDiscountPercent::Remove(GameCore::Player::Treasury& treasury) const {
    treasury.ChangeLeviedUnitUpgradeDiscountPercent(Simulation::Subtract(0, amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameCore::City {

// XP2 pending 0x28890c0
AutoVariableString Gold::toString() const {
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
    ::xp2::unimplemented(0x28890c0);
}

} // namespace GameCore::City

namespace GameCore::Player {

// XP2 pending 0x2b99a40
void Treasury::Destruct() {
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
    ::xp2::unimplemented(0x2b99a40);
}

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234cd20
const char* AdjustGoldDispersal::GetTypeName() { return "EFFECT_ADJUST_GOLD_DISPERSAL"; }

// Linux XP2 RVA 0x234cd30
void AdjustGoldDispersal::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x248d580
void AdjustGoldDispersal::Construct() {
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
    ::xp2::unimplemented(0x248d580);
}

// Linux XP2 RVA 0x234dc20
const char* AdjustMultiplyTreasury::GetTypeName() { return "EFFECT_ADJUST_MULTIPLY_TREASURY"; }

// Linux XP2 RVA 0x234dc30
void AdjustMultiplyTreasury::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2491670
void AdjustMultiplyTreasury::Construct() {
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
    ::xp2::unimplemented(0x2491670);
}

// Linux XP2 RVA 0x234ea80
const char* AdjustPlayerGoldInterestPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GOLD_INTEREST_PERCENT"; }

// Linux XP2 RVA 0x234ea90
void AdjustPlayerGoldInterestPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24961f0
void AdjustPlayerGoldInterestPercent::Construct() {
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
    ::xp2::unimplemented(0x24961f0);
}

// Linux XP2 RVA 0x23d3d40
const char* AdjustPlayerLeviedUnitUpgradeDiscountPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_LEVIED_UNIT_UPGRADE_DISCOUNT_PERCENT"; }

// Linux XP2 RVA 0x23d3d50
void AdjustPlayerLeviedUnitUpgradeDiscountPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2600af0
void AdjustPlayerLeviedUnitUpgradeDiscountPercent::Construct() {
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
    ::xp2::unimplemented(0x2600af0);
}

// Linux XP2 RVA 0x2351e80
const char* AdjustPlayerUnitUpgradeDiscountPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_UPGRADE_DISCOUNT_PERCENT"; }

// Linux XP2 RVA 0x2351e90
void AdjustPlayerUnitUpgradeDiscountPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a2780
void AdjustPlayerUnitUpgradeDiscountPercent::Construct() {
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
    ::xp2::unimplemented(0x24a2780);
}

// Linux XP2 RVA 0x2359520
const char* AdjustUnitMaintenanceDiscount::GetTypeName() { return "EFFECT_ADJUST_UNIT_MAINTENANCE_DISCOUNT"; }

// Linux XP2 RVA 0x2359530
void AdjustUnitMaintenanceDiscount::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c08c0
void AdjustUnitMaintenanceDiscount::Construct() {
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
    ::xp2::unimplemented(0x24c08c0);
}

// Linux XP2 RVA 0x23a9e70
const char* AdjustWMDMaintenanceModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_WMD_MAINTENANCE_MODIFIER"; }

// Linux XP2 RVA 0x23a9e80
void AdjustWMDMaintenanceModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25973b0
void AdjustWMDMaintenanceModifier::Construct() {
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
    ::xp2::unimplemented(0x25973b0);
}

} // namespace GameEffects::Effects
