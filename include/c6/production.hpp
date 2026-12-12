#pragma once

#include "c6/attribute.hpp"
#include "c6/estimates.hpp"
#include "c6/growth.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <span>
#include <vector>

namespace c6 {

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

// Whole-cost queries bound to the city and its owner. Only the front
// order's query is called. Building and district queries take a feature index.
struct ProductionCostQueries {
    std::function<std::int32_t(std::int32_t index, std::int32_t formation)> unit;
    std::function<std::int32_t(std::int32_t index, std::int32_t feature)> building;
    std::function<std::int32_t(std::int32_t index, std::int32_t feature)> district;
    std::function<std::int32_t(std::int32_t index)> project;
};

struct DistrictBuildingModifier {
    std::int32_t district;
    std::int32_t percent;
    bool operator==(const DistrictBuildingModifier&) const = default;
};

enum class ProductionOwnerTurn { invalid, inactive, active };

struct CityBuilding {
    std::int16_t location = -1;
    std::int16_t era_created = -1;
    bool pillaged = false;
};

struct CityBuildings {
    std::vector<CityBuilding> entries;  // One per building definition.

    [[nodiscard]] std::int32_t GetBuildingLocation(std::int32_t index) const noexcept;
    void SetBuildingLocation(std::int32_t index, std::int32_t plot) noexcept;
    [[nodiscard]] bool HasBuilding(std::int32_t index) const noexcept;
    [[nodiscard]] bool IsPillaged(std::int32_t index) const noexcept;
    [[nodiscard]] std::int32_t GetNumBuildingsAtLocation(std::int32_t plot) const noexcept;
    [[nodiscard]] std::int32_t GetEraCreated(std::int32_t index) const;
    void SetEraCreatedToGameEra(std::int32_t index, std::int32_t game_era);
};

struct BuildingStats {
    std::vector<std::int32_t> counts;  // Game-wide, in definition order.
    std::int32_t fallback = 0;

    void OnBuildingConstructed(std::int32_t index, std::int32_t plot, bool constructed);
    [[nodiscard]] std::int32_t GetNumBuildingsBuilt(std::int32_t index) const;
};

// Borrowed for one update. Positive completion bonuses use the definition's
// original cost and a player yield sink, independently of recurring city yields.
struct BuildingCompletion {
    CityBuildings& buildings;
    std::int32_t game_era;
    BuildingStats* stats = nullptr;
    std::int32_t definition_cost = 0;
    Economic economic{100};
    std::span<const std::int32_t> yield_percent{};
    std::function<void(std::int32_t yield, std::int32_t amount_q8)> grant_yield{};
};

struct BuildProgressStatus {
    std::int32_t cost = 0;
    std::int32_t progress_q8 = 0;
    bool finished = false;
};

// Borrow a city's production query and its pending project yields.
struct BuildYields {
    std::function<GameAttribute(std::uint32_t kind)> calculate;
    std::function<void()> clear_project;
};

enum class QueueChange : std::uint32_t { new_front = 0xd3a03c77, cleared = 0x6f471c0c };

// Bind to the owning city. A new front handler may itself reject and remove
// its front with JustPopFront, leaving another entry to check.
struct QueueEffects {
    bool uninitializing = false;
    bool delayed_death = false;
    std::function<void(const BuildQueueNode&)> release_reservation{};
    std::array<std::function<bool()>, 4> new_front{}; // ProductionKind order
    std::function<void(QueueChange)> report{};
    std::function<void()> choose_production{};
};

struct CityBuildQueue {
    std::vector<BuildQueueNode> entries;
    [[nodiscard]] const BuildQueueNode* Front() const noexcept;
    [[nodiscard]] BuildQueueNode* Front() noexcept;
    std::vector<std::int32_t> units_q8;
    std::vector<std::int32_t> buildings_q8;
    std::vector<std::int16_t> construction_plots;  // Building index, -1 if absent.
    std::vector<std::int32_t> districts_q8;
    std::vector<std::int32_t> projects_q8;
    std::vector<DistrictBuildingModifier> district_building_modifiers;
    std::int32_t overflow_q8 = 0;
    std::int32_t salvage_q8 = 0;
    std::uint32_t previous_type_hash = 0;
    bool pending_front = false;
    QueueEffects effects{};

    [[nodiscard]] std::uint32_t GetSize() const noexcept;
    [[nodiscard]] const BuildQueueNode* GetAt(std::uint32_t index) const noexcept;
    void OnRemoveFrontEntry();
    void JustPopFront();
    void PopFront();
    bool OnNewFrontEntry();
    bool DoNewFrontCheck();
    void Clear();
    void CheckProduction();

    [[nodiscard]] std::uint32_t NumEntries(ProductionItem item) const noexcept;
    [[nodiscard]] bool IsBuildingQueued(std::int32_t index) const noexcept;
    [[nodiscard]] std::int32_t GetCurrentProduction(ProductionKind kind) const noexcept;
    [[nodiscard]] std::int32_t GetCurrentProductionTypeModifier() const noexcept;
    [[nodiscard]] std::uint32_t GetCurrentProductionKind() const noexcept;
    [[nodiscard]] std::uint32_t GetPreviousProductionTypeHash() const noexcept;
    [[nodiscard]] std::int32_t GetCurrentBuildProgress() const;  // raw Q8
    [[nodiscard]] std::int32_t GetCurrentBuildProgressRequired(const ProductionCostQueries& costs) const;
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

    [[nodiscard]] std::int32_t GetConstructionPlot(std::int32_t index) const noexcept;
    void SetConstructionPlot(std::int32_t index, std::int32_t plot) noexcept;
    bool PostCreateBuilding(std::int32_t index, std::int32_t plot, const BuildingCompletion& completion);
    bool CheckIfBuildingFinished(const ProductionRules& rules, BuildProgressStatus& status,
        const BuildingCompletion* completion = nullptr);

    // Ordinary, already validated orders. True means the front was completed
    // in the queue. Gameplay effects such as unit creation are outside this component.
    bool AddProgress(const ProductionRules& rules, std::int32_t amount_q8,
        std::int32_t base_q8, bool allow_overflow, const BuildingCompletion* completion = nullptr);
    bool AddProgress(const ProductionRules& rules, std::int32_t amount_q8,
        const BuildingCompletion* completion = nullptr);
    bool FinishProgress(const ProductionRules& rules, const BuildingCompletion* completion = nullptr);
    bool AddSalvageProgress(const ProductionRules& rules, std::int32_t amount_q8,
        ProductionOwnerTurn owner_turn, const BuildingCompletion* completion = nullptr);
    bool DoBuilds(const ProductionRules& rules, const BuildYields& yields,
        const BuildingCompletion* completion = nullptr);
    bool DoTurnActivate(const ProductionRules& rules, const BuildYields& yields,
        const BuildingCompletion* completion = nullptr);
    bool DoTurnActivate(const ProductionRules& rules, std::int32_t yield_q8, std::int32_t base_q8,
        const BuildingCompletion* completion = nullptr);
    void ClearOverflow() noexcept;
};

}  // namespace c6
