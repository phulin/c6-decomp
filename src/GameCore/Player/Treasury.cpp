#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/Score/Player.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include "GameEffects/Effects/Treasury.hpp"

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
Treasury::Treasury(Simulation::Int player_id, Simulation::ArchiveSync* sync)
    : player_id_(player_id), m_syncArchive(*this, "PlayerTreasury", sync) {}

Treasury::Treasury(Instance& player, Simulation::ArchiveSync* sync)
    : Treasury(player.GetID(), sync) {
    m_pPlayer = &player;
}

// Linux XP2 RVA 0x2b99af0
void Treasury::Initialize(Instance& player) {
    m_pPlayer = &player;
    player_id_ = player.GetID();
    Reset();
    archive_id = player.IsParticipant() ? ComponentID{PlayerTypes(GetPlayer()), 0, ComponentID::PLAYER_TREASURY}.GetBits() : UINT32_MAX;
    m_syncArchive.SetID(archive_id);
}

// Linux XP2 RVA 0x2b9c7f0
Simulation::Int Treasury::GetPlayer() const noexcept {
    return m_pPlayer.IsNULL() ? player_id_ : m_pPlayer->GetID();
}

// Standalone scenarios have no live parent.
void Treasury::Initialize(Simulation::Int player_id, bool participant) {
    m_pPlayer = nullptr;
    player_id_ = player_id;
    Reset();
    archive_id = participant ? ComponentID{PlayerTypes(GetPlayer()), 0, ComponentID::PLAYER_TREASURY}.GetBits() : UINT32_MAX;
    m_syncArchive.SetID(archive_id);
}

// Linux XP2 RVA 0x2b99b90
void Treasury::Reset() {
    m_xGoldBalance.edit().raw = 0;
    m_xGoldRateChange.edit().raw = 0;
    m_xCachedNetIncomeExcludingTrade.edit().raw = 0;
    m_xCachedNetIncome.edit().raw = 0;
    m_xGoldInterestPercent.edit().raw = 0;
    m_iMaintDiscountPerUnit.edit() = 0;
    m_iBankruptcyAmenities.edit() = 0;
    m_iUnitUpgradeDiscountPercent.edit() = 0;
    m_iMaintDiscountPerWMDModifier.edit() = 0;
    m_iLeviedUnitUpgradeDiscountPercent.edit() = 0;
    auto& dispersal = m_axGoldDispersalChange.edit();
    dispersal.clear();
    if (Context::Globals::GetContext() && Context::Globals::GetDefinitions())
        dispersal.resize(Definitions::GetImprovementDefinitions().GetCount());
    m_aiGoldDiplomaticDeals.edit().clear();
}

// Linux XP2 RVA 0x2b99cf0
void Treasury::Uninitialize() {
    m_axGoldDispersalChange.edit().clear();
    m_aiGoldDiplomaticDeals.edit().clear();
    archive_id = UINT32_MAX;
    m_syncArchive.SetID(archive_id);
}

// Linux XP2 RVA 0x24212f0
void Treasury::ChangeGoldDispersalForImprovement(Simulation::Int type, Simulation::Int delta_q8) {
    if (type < 0) return;
    auto& values = m_axGoldDispersalChange.edit();
    if (unsigned(type) >= values.size()) values.resize(std::size_t(type) + 1);
    auto& amount = values[type].raw;
    amount = Simulation::Add(amount, delta_q8);
}

// Linux XP2 RVA 0x20a8db0
Simulation::Int Treasury::GetMaintDiscountPerUnit() const noexcept {
    return m_iMaintDiscountPerUnit.m_value;
}

// Linux XP2 RVA 0x243b960
void Treasury::SetMaintDiscountPerUnit(Simulation::Int value) noexcept {
    m_iMaintDiscountPerUnit.edit() = value;
}

// Linux XP2 RVA 0x2422c10
void Treasury::ChangeMaintDiscountPerUnit(Simulation::Int delta) noexcept {
    SetMaintDiscountPerUnit(Simulation::Add(m_iMaintDiscountPerUnit.m_value, delta));
}

// Linux XP2 RVA 0x2b9cdc0
Simulation::Int Treasury::GetMaintDiscountPerWMDModifier() const noexcept {
    return m_iMaintDiscountPerWMDModifier.m_value;
}

// Linux XP2 RVA 0x24290c0
void Treasury::ChangeMaintDiscountPerWMDModifier(Simulation::Int delta) noexcept {
    m_iMaintDiscountPerWMDModifier.edit() = Simulation::Add(m_iMaintDiscountPerWMDModifier.m_value, delta);
}

// Linux XP2 RVA 0x2bf5460
Simulation::Int Treasury::GetUnitUpgradeDiscountPercent() const noexcept {
    return m_iUnitUpgradeDiscountPercent.m_value;
}

// Linux XP2 RVA 0x243b490
void Treasury::SetUnitUpgradeDiscountPercent(Simulation::Int value) noexcept {
    m_iUnitUpgradeDiscountPercent.edit() = value;
}

// Linux XP2 RVA 0x2421c20
void Treasury::ChangeUnitUpgradeDiscountPercent(Simulation::Int delta) noexcept {
    SetUnitUpgradeDiscountPercent(Simulation::Add(m_iUnitUpgradeDiscountPercent.m_value, delta));
}

// Linux XP2 RVA 0x2bf5480
Simulation::Int Treasury::GetLeviedUnitUpgradeDiscountPercent() const noexcept {
    return m_iLeviedUnitUpgradeDiscountPercent.m_value;
}

// Linux XP2 RVA 0x243ce10
void Treasury::SetLeviedUnitUpgradeDiscountPercent(Simulation::Int value) noexcept {
    m_iLeviedUnitUpgradeDiscountPercent.edit() = value;
}

// Linux XP2 RVA 0x242c520
void Treasury::ChangeLeviedUnitUpgradeDiscountPercent(Simulation::Int delta) noexcept {
    SetLeviedUnitUpgradeDiscountPercent(Simulation::Add(m_iLeviedUnitUpgradeDiscountPercent.m_value, delta));
}

// Linux XP2 RVA 0x206f700
Simulation::Int Treasury::GetGoldBalance() const noexcept {
    return m_xGoldBalance.m_value.raw;
}

// Linux XP2 RVA 0x2b9a3a0
void Treasury::SetGoldBalance(Simulation::Int balance_q8) {
    if (balance_q8 == m_xGoldBalance.m_value.raw) return;
    m_xGoldBalance.edit().raw = balance_q8;
    if (gold_report) gold_report(GetPlayer());
    if (gold_signal) gold_signal(GetPlayer(), m_xGoldBalance.m_value.raw >> 8);
}

// Linux XP2 RVA 0x2b9a240
void Treasury::ChangeGoldBalance(Simulation::Int delta_q8) {
    SetGoldBalance(Simulation::Saturate(Simulation::Wide{m_xGoldBalance.m_value.raw} + delta_q8));
}

// Linux XP2 RVA 0x2b9ad80
void Treasury::MultiplyGoldBalance(Simulation::Int percent_q8) {
    SetGoldBalance(Simulation::Saturate(Simulation::Percentage(m_xGoldBalance.m_value.raw, Simulation::Add(Simulation::full_percent, percent_q8))));
}

// Common comparison for the four city lookups in purchase.cpp.
bool Treasury::CanAfford(std::optional<Simulation::Int> city_quote) const noexcept {
    return city_quote && *city_quote <= (m_xGoldBalance.m_value.raw >> 8);
}

// Linux XP2 RVA 0x2b3d410
Simulation::Int Treasury::GetGoldRateChange() const noexcept {
    return m_xGoldRateChange.m_value.raw;
}

// Linux XP2 RVA 0x2b35590
void Treasury::ChangeGoldRateChange(Simulation::Int delta_q8) {
    SetGoldRateChange(Simulation::Add(GetGoldRateChange(), delta_q8));
}

// Linux XP2 RVA 0x2b9ac30
void Treasury::SetGoldRateChange(Simulation::Int rate_q8) {
    if (rate_q8 == GetGoldRateChange()) return;
    m_xGoldRateChange.edit().raw = rate_q8;
    if (gold_report) gold_report(GetPlayer());
    if (gold_signal) gold_signal(GetPlayer(), m_xGoldBalance.m_value.raw >> 8);
}

// Linux XP2 RVA 0x2b9c960
Simulation::Int Treasury::GetGoldInterestPercent() const noexcept {
    return m_xGoldInterestPercent.m_value.raw;
}

// Linux XP2 RVA 0x2b9ad00
void Treasury::ChangeGoldInterestPercent(Simulation::Int delta_q8) noexcept {
    m_xGoldInterestPercent.edit().raw = std::max<Simulation::Int>(0, Simulation::Add(m_xGoldInterestPercent.m_value.raw, delta_q8));
}

// Linux XP2 RVA 0x20a8d60
Simulation::Int Treasury::GetLastIncome() const noexcept {
    return m_xCachedNetIncome.m_value.raw;
}

// Linux XP2 RVA 0x206f350
Simulation::Int Treasury::GetLastIncomeExcludingTrade() const noexcept {
    return m_xCachedNetIncomeExcludingTrade.m_value.raw;
}

// Linux XP2 RVA 0x271a2d0
Simulation::Int Treasury::GetBankruptcyAmenities() const noexcept {
    return m_iBankruptcyAmenities.m_value;
}

// Linux XP2 RVA 0x2b9b140
void Treasury::ChangeGoldDiplomaticDeal(Simulation::GoldDealKey key, bool add, const Simulation::TreasuryInputs& inputs) {
    if (add) {
        m_aiGoldDiplomaticDeals.edit().push_back(key);
    } else {
        auto& deals = m_aiGoldDiplomaticDeals.edit();
        for (auto it = deals.begin(); it != deals.end();)
            if (*it == key) it = deals.erase(it);
            else ++it;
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
    for (const auto& key : m_aiGoldDiplomaticDeals.m_value) {
        const auto item = inputs.deal_items.find(key);
        if (item != inputs.deal_items.end() && item->second.to_player == GetPlayer()) {
            base = Simulation::Add(base, Simulation::WholeToQ8(item->second.gold));
        }
    }
    base = Simulation::Add(base, Simulation::WholeToQ8(inputs.delegations));
    base = Simulation::Add(base, Simulation::WholeToQ8(inputs.embassies));
    if (inputs.monopolies > 0) {
        base = Simulation::Add(base, Simulation::WholeToQ8(inputs.monopolies));
    }
    if (m_xGoldInterestPercent.m_value.raw > 0) {
        const auto interest = static_cast<Simulation::Int>(Simulation::Percentage(m_xGoldBalance.m_value.raw, m_xGoldInterestPercent.m_value.raw));
        base = Simulation::Add(base, std::min(interest, 1000 * Simulation::scale));
    }
    base = Simulation::Add(base, m_xGoldRateChange.m_value.raw);

    result.modifier.total_q8 = Simulation::Add(inputs.tributaries_percent_q8, inputs.great_people_percent_q8);
    return result;
}

// Linux XP2 RVA 0x2b9a0c0
Simulation::Int Treasury::CalculateGoldYieldExcludingTrade(const Simulation::TreasuryInputs& inputs) {
    m_xCachedNetIncomeExcludingTrade.edit().raw = GetGoldYield(inputs);
    for (const auto& key : m_aiGoldDiplomaticDeals.m_value) {
        const auto item = inputs.deal_items.find(key);
        if (item == inputs.deal_items.end()) {
            continue;
        }
        const auto& deal = item->second;
        const auto amount = Simulation::WholeToQ8(deal.gold);
        if (deal.to_player == GetPlayer()) {
            m_xCachedNetIncomeExcludingTrade.edit().raw = Simulation::Subtract(m_xCachedNetIncomeExcludingTrade.m_value.raw, amount);
        } else if (deal.from_player == GetPlayer()) {
            m_xCachedNetIncomeExcludingTrade.edit().raw = Simulation::Add(m_xCachedNetIncomeExcludingTrade.m_value.raw, amount);
        }
    }
    return m_xCachedNetIncomeExcludingTrade.m_value.raw;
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
            if (live ? view.HasDistrict(live->Yields().defs, index, true, false) && !live->AreAllPillaged(index)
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
    for (const auto& key : m_aiGoldDiplomaticDeals.m_value) {
        const auto item = inputs.deal_items.find(key);
        if (item == inputs.deal_items.end() || item->second.from_player != GetPlayer()) continue;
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
        const auto children = manager.GetPairings().GetNumChildren(Simulation::UnitLifetime::GetComponentID(unit));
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
    const auto balance = m_xGoldBalance.m_value.raw >> 8;
    if (balance >= 0) return 0;
    const auto& rules = bankruptcy_rules;
    if (balance <= rules.amenity_line) {
        m_iBankruptcyAmenities.edit() = 1;
        const auto extra = Simulation::SubsequentPenalties(balance, rules.amenity_line, rules.amenity_interval);
        m_iBankruptcyAmenities.edit() = Simulation::Add(m_iBankruptcyAmenities.m_value, extra);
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
    m_xCachedNetIncome.edit().raw = GetGoldYield(inputs);
    m_xCachedNetIncome.edit().raw = Simulation::Subtract(m_xCachedNetIncome.m_value.raw, ApplySiphonLosses(inputs.cities));
    m_xCachedNetIncome.edit().raw = Simulation::Subtract(m_xCachedNetIncome.m_value.raw, GetTotalMaintenance(inputs));
    CalculateGoldYieldExcludingTrade(inputs);
    ChangeGoldBalance(m_xCachedNetIncome.m_value.raw);
    if (m_xGoldBalance.m_value.raw < 0) {
        const auto attempts = inputs.unit_manager && !disband
            ? ApplyBankruptcyPenalties([&] { DisbandUnit(*inputs.unit_manager, inputs.units); })
            : ApplyBankruptcyPenalties(disband);
        SetGoldBalance(0);
        return attempts;
    }
    m_iBankruptcyAmenities.edit() = 0;
    return 0;
}

} // namespace GameCore::Player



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

// Linux XP2 RVA 0x2b99a40
Treasury::~Treasury() = default;

} // namespace GameCore::Player
