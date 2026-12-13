#pragma once

#include "c6/attribute.hpp"

#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace c6 {

struct DistrictUpkeep {
    std::int32_t cost;
    bool present;  // HasDistrict(type, true, false)
    bool all_pillaged;
};

struct CityYields;
struct CityPurchase;
struct PlotCoord;

struct CityGold {
    std::int32_t yield_q8 = 0;
    std::int32_t siphoned_gold = 0;  // Outstanding loss, in whole gold.
    std::span<const std::int32_t> building_costs{};
    std::span<const DistrictUpkeep> districts{};
    const CityYields* rates = nullptr;
    std::int32_t park_tourism = 0;

    [[nodiscard]] std::int32_t GetSiphonedGold() const noexcept;
    void ChangeSiphonedGold(std::int32_t delta) noexcept;
};

struct UnitUpkeep {
    std::int32_t cost;
    std::int32_t singles;
    std::int32_t corps;
    std::int32_t armies;
};

struct WmdUpkeep {
    std::int32_t cost;
    std::int32_t count;
};

struct DisbandCandidate {
    std::uint32_t id;
    std::int32_t cost;
    std::int32_t children;
    std::int32_t promotions;
};

using GoldDealKey = std::pair<std::uint32_t, std::uint32_t>;

struct GoldDeal {
    std::int32_t from_player;
    std::int32_t to_player;
    std::int32_t gold;
};

// Resolved inputs for one player's turn. Each cost and count is per definition.
struct TreasuryInputs {
    bool gold_enabled = true;
    bool in_anarchy = false;
    std::span<CityGold> cities{};
    std::span<const UnitUpkeep> units{};
    std::span<const WmdUpkeep> wmds{};
    std::map<GoldDealKey, GoldDeal> deal_items{};
    std::int32_t beliefs_q8 = 0;
    std::int32_t tokens_q8 = 0;
    std::int32_t tributaries_q8 = 0;
    std::int32_t delegations = 0;
    std::int32_t embassies = 0;
    std::int32_t monopolies = 0;  // Supply zero when unavailable.
    std::int32_t tributaries_percent_q8 = 0;
    std::int32_t great_people_percent_q8 = 0;
    std::int32_t park_gold_per_tourism = 0;
};

class Treasury {
public:
    explicit Treasury(std::int32_t player_id) noexcept : player_id_(player_id) {}

    [[nodiscard]] std::int32_t GetGoldBalance() const noexcept;
    void SetGoldBalance(std::int32_t balance_q8);
    void ChangeGoldBalance(std::int32_t delta_q8);
    void MultiplyGoldBalance(std::int32_t percent_q8);
    std::function<void(std::int32_t player)> gold_report{}; // Event 0x20f2116e.
    std::function<void(std::int32_t player, std::int32_t whole)> gold_signal{}; // Game +0x9f0.
    [[nodiscard]] bool CanAffordUnit(std::uint32_t city, std::int32_t unit,
        std::int32_t formation, const CityPurchase&) const;
    [[nodiscard]] bool CanAffordBuilding(std::uint32_t city, std::int32_t building, const CityPurchase&) const;
    [[nodiscard]] bool CanAffordDistrict(std::uint32_t city, std::int32_t district, const CityPurchase&) const;
    [[nodiscard]] bool CanAffordPlot(std::uint32_t city, PlotCoord, const CityPurchase&) const;
    // An absent quote represents an unavailable city.
    [[nodiscard]] bool CanAfford(std::optional<std::int32_t> city_quote) const noexcept;
    [[nodiscard]] std::int32_t GetGoldRateChange() const noexcept;
    void ChangeGoldRateChange(std::int32_t delta_q8) noexcept;
    void SetGoldRateChange(std::int32_t rate_q8) noexcept;
    [[nodiscard]] std::int32_t GetGoldInterestPercent() const noexcept;
    void ChangeGoldInterestPercent(std::int32_t delta_q8) noexcept;
    [[nodiscard]] std::int32_t GetLastIncome() const noexcept;
    [[nodiscard]] std::int32_t GetLastIncomeExcludingTrade() const noexcept;
    [[nodiscard]] std::int32_t GetBankruptcyAmenities() const noexcept;

    std::map<std::int32_t, std::int32_t> dispersal_gold_q8{};
    [[nodiscard]] std::int32_t GetGoldDispersalForImprovmenet(std::int32_t type) const;
    std::int32_t maintenance_discount_per_unit = 0;
    std::int32_t wmd_maintenance_modifier = 0;

    void ChangeGoldDiplomaticDeal(GoldDealKey key, bool add, const TreasuryInputs& inputs);
    [[nodiscard]] GameAttribute CalculateGoldYield(const TreasuryInputs& inputs) const;
    [[nodiscard]] std::int32_t GetGoldYield(const TreasuryInputs& inputs) const;
    std::int32_t CalculateGoldYieldExcludingTrade(const TreasuryInputs& inputs);
    [[nodiscard]] static std::int32_t CalculateMaintenanceFromCities(std::span<const CityGold> cities);
    [[nodiscard]] std::int32_t CalculateUnitMaintenance(std::span<const UnitUpkeep> units) const;
    [[nodiscard]] std::int32_t CalculateWMDMaintenance(std::span<const WmdUpkeep> wmds) const;
    [[nodiscard]] std::int32_t GetTotalMaintenance(const TreasuryInputs& inputs) const;
    [[nodiscard]] static std::int32_t ApplySiphonLosses(std::span<CityGold> cities);

    // Candidates must follow player unit iteration order. Zero means no selection.
    [[nodiscard]] std::uint32_t SelectUnitToDisband(std::span<const DisbandCandidate> units) const;
    // Return the number of requested disbands. A supplied handler runs once per
    // request while the balance is still negative and owns any unit mutations.
    [[nodiscard]] std::int32_t ApplyBankruptcyPenalties(const std::function<void()>& disband = {});
    [[nodiscard]] std::int32_t DoTaxForGold(
        const TreasuryInputs& inputs, const std::function<void()>& disband = {});

private:
    std::int32_t player_id_;
    std::int32_t balance_q8_ = 0;
    std::int32_t rate_q8_ = 0;
    std::int32_t income_q8_ = 0;
    std::int32_t interest_percent_q8_ = 0;
    std::int32_t excluding_trade_q8_ = 0;
    std::int32_t bankruptcy_amenities_ = 0;
    std::vector<GoldDealKey> deals_;
};

}  // namespace c6
