#pragma once

#include <cstdint>
#include <vector>

namespace c6 {

namespace Utilities {

// Costs count whole production. Progress and rate are raw signed Q8 values.
[[nodiscard]] std::int32_t ComputeTurnsLeft(
    std::int32_t cost, std::int32_t progress_q8, std::int32_t rate_q8) noexcept;
[[nodiscard]] std::int32_t ComputePercentComplete(std::int32_t cost, std::int32_t progress_q8);

}  // namespace Utilities

enum class ProductionKind : std::int32_t { unit, building, district, project };

struct ProductionItem {
    ProductionKind kind;
    std::int32_t index;
    bool operator==(const ProductionItem&) const = default;
};

struct BuildQueueNode {
    ProductionItem item;
    std::int32_t formation = 0;
    bool operator==(const BuildQueueNode&) const = default;
};

// Resolved for one item at the time of the query or update. Use identity
// multipliers for inapplicable plot conditions and ordinary buildings.
struct ProductionRules {
    std::int32_t cost = 0;
    std::uint32_t type_hash = 0;
    std::int32_t multiplier_q8 = 256;
    std::int32_t government_percent = 0;
    std::int32_t unit_percent = 0;
    std::int32_t district_percent = 0;
    std::int32_t wonder_percent = 0;
    std::int32_t prerequisite_district = -1;
    bool wonder = false;
    std::int32_t wonder_q8 = 256;
    std::int32_t non_wonder_q8 = 256;
    std::int32_t river_q8 = 256;
    std::int32_t natural_wonder_q8 = 256;
    std::int32_t adjacent_city_river_q8 = 256;
};

struct DistrictBuildingModifier {
    std::int32_t district;
    std::int32_t percent;
    bool operator==(const DistrictBuildingModifier&) const = default;
};

enum class ProductionOwnerTurn { invalid, inactive, active };

struct CityBuildQueue {
    std::vector<BuildQueueNode> entries;
    std::vector<std::int32_t> units_q8;
    std::vector<std::int32_t> buildings_q8;
    std::vector<std::int32_t> districts_q8;
    std::vector<std::int32_t> projects_q8;
    std::vector<DistrictBuildingModifier> district_building_modifiers;
    std::int32_t overflow_q8 = 0;
    std::int32_t salvage_q8 = 0;
    std::uint32_t previous_type_hash = 0;

    [[nodiscard]] std::uint32_t NumEntries(ProductionItem item) const noexcept;
    [[nodiscard]] bool IsBuildingQueued(std::int32_t index) const noexcept;
    [[nodiscard]] std::int32_t GetCurrentProduction(ProductionKind kind) const noexcept;
    [[nodiscard]] std::int32_t GetCurrentProductionTypeModifier() const noexcept;
    [[nodiscard]] std::uint32_t GetCurrentProductionKind() const noexcept;
    [[nodiscard]] std::uint32_t GetPreviousProductionTypeHash() const noexcept;
    [[nodiscard]] std::int32_t GetCurrentBuildProgress() const;  // raw Q8
    [[nodiscard]] std::int32_t GetProgress(ProductionItem item) const;  // whole
    [[nodiscard]] bool HasProductionProgress(ProductionItem item) const;
    [[nodiscard]] std::int32_t GetPercentComplete(ProductionItem item, std::int32_t cost) const;
    void SetBuildingPercentComplete(std::int32_t index, std::int32_t cost, std::int32_t percent);
    void SetDistrictPercentComplete(std::int32_t index, std::int32_t cost, std::int32_t percent);

    void AddDistrictBuildingModifier(std::int32_t district, std::int32_t percent);
    void RemoveDistrictBuildingModifier(std::int32_t district, std::int32_t percent);
    [[nodiscard]] std::int32_t GetTotalDistrictBuildingModifier(std::int32_t district) const noexcept;

    [[nodiscard]] std::int32_t GetTurnsLeft(ProductionItem item, const ProductionRules& rules,
        std::int32_t yield_q8, std::int32_t adjustment_q8 = 0) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(const ProductionRules& rules, std::int32_t yield_q8) const;

    // Ordinary, already validated orders. True means the front was completed
    // in the queue. Gameplay effects such as unit creation are outside this component.
    bool AddProgress(const ProductionRules& rules, std::int32_t amount_q8,
        std::int32_t base_q8, bool allow_overflow);
    bool AddProgress(const ProductionRules& rules, std::int32_t amount_q8);
    bool FinishProgress(const ProductionRules& rules);
    bool AddSalvageProgress(const ProductionRules& rules, std::int32_t amount_q8,
        ProductionOwnerTurn owner_turn);
    bool DoTurnActivate(const ProductionRules& rules, std::int32_t yield_q8, std::int32_t base_q8);
    void ClearOverflow() noexcept;
};

}  // namespace c6
