#pragma once

#include "c6/attribute.hpp"
#include "c6/estimates.hpp"
#include "c6/growth.hpp"
#include "c6/stockpile.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>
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
    [[nodiscard]] std::int32_t GetBuildingType() const noexcept;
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

struct BuildingStartCost {
    std::int32_t building;
    std::int32_t resource;
    std::int32_t amount;
};

struct TrainingDefinition {
    std::string type{};
    std::int32_t cost = 0; // Unadjusted definition cost for completion yields.
    std::optional<std::int32_t> formation_class{};
    std::optional<std::int32_t> population_cost{};
    std::int32_t strategic_resource = -1;
    std::optional<std::int32_t> resource_cost{}; // Unit_XP2 row
    std::span<const std::int32_t> upgrades{}; // -1 for a missing reference
    std::int32_t technology = -1;
    std::int32_t civic = -1;
    std::int32_t prerequisite_population = 0;
    bool major_only = false;
};

struct PlayerUnitProduction {
    struct Entry {
        std::int32_t multiplier_q8 = 256;
        std::int32_t extra_copies = 0;
        std::int32_t resource_cost = 0;
    };
    std::vector<Entry> entries{};
    [[nodiscard]] std::int32_t GetUnitProductionMultiplier(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetExtraUnitCopy(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetResourceCost(std::int32_t index, std::int32_t formation,
        bool has_definition = true) const;
    std::int32_t RecomputeResourceCost(std::int32_t index, const TrainingDefinition& definition,
        const Economic& economic);
};

struct CityUnitModifier {
    std::int32_t production_q8 = 0;
    std::int32_t formation_discount_q8 = 0;
    std::int32_t extra_copies = 0;
};

enum class UnitProductionEvent : std::uint32_t {
    front = 0x2842ce14, progress = 0x4d2a6519, finished = 0x3182bc8e
};

// Borrow the owner, city and catalog for as long as the queue is bound.
// Creation is bound to the city's location. A failed creation returns no ID.
struct UnitTraining {
    std::span<const TrainingDefinition> definitions;
    const PlayerUnitProduction& player;
    City* city;
    bool major = true;
    PlayerResources* resources = nullptr;
    ResourceEffects resource_effects{};
    std::function<void(std::int32_t resource, std::int32_t amount)> consume_for_unit{};
    std::function<bool(std::int32_t technology)> has_tech{};
    std::function<bool(std::int32_t civic)> has_civic{};
    std::function<std::int32_t(std::int32_t unit)> build_unit{};
    // Remaining player, domain, obsolescence, building and world checks.
    std::function<bool(std::int32_t unit, std::int32_t formation, bool queued)> requirements{};
    // Resolve cost and hash if a unit update exposes a different front.
    std::function<ProductionRules(const BuildQueueNode&)> rules_for{};
    Economic economic{100};
    std::span<const std::int32_t> yield_percent{};
    std::function<void(std::int32_t yield, std::int32_t amount_q8)> grant_yield{};
    std::function<std::optional<std::uint32_t>(std::int32_t unit, std::int32_t formation)> create_unit{};
    std::function<void(std::uint32_t id)> game_signal{};
    std::function<void(std::uint32_t id)> player_signal{};
    bool settler_consume_pop = true;
    std::span<const std::int32_t> population_unit_created{};
    const PopulationEffects* population_effects = nullptr;
    std::function<void(UnitProductionEvent, std::int32_t unit, std::int32_t formation)> report{};

    [[nodiscard]] bool HasPrerequisites(const TrainingDefinition& definition) const;
    [[nodiscard]] std::int32_t GetNextUpgrade(const TrainingDefinition& definition) const;
    [[nodiscard]] std::int32_t GetNextUpgrade(std::int32_t index) const;
    [[nodiscard]] bool CheckForUnitUpgradeCycle(const TrainingDefinition& definition) const;
    [[nodiscard]] std::int32_t GetAvailableUpgrade(const TrainingDefinition& definition) const;
};

enum class BuildingEvent : std::uint32_t {
    started = 0x07c83dae, removed = 0xe074eef4, progress = 0x4d2a6519,
    plot_progress = 0xe66012a7, order_removed = 0x2842ce14, revealed = 0x037a1bee
};

struct BuildingWork {
    std::string type{};
    std::span<const BuildingStartCost> costs{};
    PlayerResources* resources = nullptr;
    ResourceEffects resource_effects{};
    std::int32_t center = -1;
    // District plots in prerequisite lookup order, already filtered for this definition.
    std::span<const std::int32_t> district_plots{};
    std::span<const std::int32_t> exclusive{};
    bool religious = false;
    std::span<const std::int32_t> religious_buildings{};
    bool shutting_down = false;
    bool visibility_disabled = false;
    std::function<bool(std::int32_t plot)> revealed{};
    std::function<void(std::int32_t building, std::int32_t plot, bool is_new)> place{};
    std::function<void(std::int32_t building, std::int32_t plot)> remove{};
    std::function<std::int32_t(std::int32_t plot)> wonder{};
    std::function<void(std::int32_t plot)> clear_wonder{};
    std::function<void(std::int32_t building, std::int32_t plot, std::int32_t percent)> update{};
    std::function<void(BuildingEvent, std::int32_t building, std::int32_t plot, std::int32_t value)> report{};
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
    const BuildingWork* work = nullptr;
};

struct ProgressUpdateParameters {
    std::int32_t amount_q8 = 0;
    std::int32_t progress_q8 = 0;
    std::int32_t multiplier_q8 = 256;
    std::string type;
    // Linux XP2 RVA 0x285f560
    ProgressUpdateParameters() = default;
};

struct BuildProgressStatus {
    // Linux XP2 RVA 0x285f5a0
    BuildProgressStatus() = default;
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
    std::function<void(std::int32_t index)> report_removed{}; // 0x2b00ae42
    std::function<void()> choose_production{};
    // When bound, handles unit front checks and reservation release internally.
    const UnitTraining* units = nullptr;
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
    bool ignore_strategic_resources = false;
    QueueEffects effects{};
    std::vector<CityUnitModifier> unit_modifiers{};
    std::int32_t strategic_resource_modifier_q8 = 0;

    void ChangeProductionModifier(std::int32_t index, std::int32_t percent);
    void ChangeCorpsArmiesProductionDiscount(std::int32_t index, std::int32_t percent);
    void ChangeStrategicResourceRequirementModifier(std::int32_t percent) noexcept;
    void ChangeExtraUnitCopy(std::int32_t index, std::int32_t delta) noexcept;
    [[nodiscard]] std::int32_t GetExtraUnitCopy(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetUnitProductionMultiplier(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetUnitResourceCost(std::int32_t index, std::int32_t formation) const;
    [[nodiscard]] bool CanTrain(std::int32_t index, std::int32_t formation, bool queued) const;
    bool OnNewFrontUnit();
    void RemoveReservedResources(const BuildQueueNode* node);
    bool AddFrontOrder(BuildQueueNode node); // Request insertion mode 2
    void UpdateUnitProgress(const BuildQueueNode& node, const ProductionRules& rules,
        ProgressUpdateParameters& update);
    bool CheckIfUnitFinished(const ProductionRules& rules, BuildProgressStatus& status);
    bool CheckIfBuildFinished(const ProductionRules& rules, BuildProgressStatus& status,
        const BuildingCompletion* completion = nullptr);

    [[nodiscard]] std::int32_t GetCurrentProductionBuilding() const noexcept;
    [[nodiscard]] bool CanIgnoreStrategicResourceRequirements() const noexcept;
    void SetIgnoreStrategicResourceRequirements(bool value) noexcept;
    [[nodiscard]] bool HasBuildingBeenPlaced(std::int32_t index) const noexcept;
    bool JustRemoveBuilding(std::int32_t index, const BuildingWork& work);
    bool PreCreateBuilding(std::int32_t index, std::int32_t requested_plot,
        const ProductionRules& rules, const BuildingCompletion& completion);
    void UpdateBuildingProgress(const BuildQueueNode& node, const ProductionRules& rules,
        ProgressUpdateParameters& update, const BuildingCompletion* completion);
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

    // True means an order completed. Bind effects.units for training and
    // completion callbacks. Without it unit orders use resolved arithmetic only.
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
