#pragma once

#include "GameCore/City/BuildQueueNode.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "TrackedAttributes.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <string>
#include <utility>
#include <vector>

class AutoVariableString;
namespace GameCore::City { struct Instance; struct Districts; }
namespace GameCore::City::Operations { struct Manager; struct Operation; }

namespace Simulation {

struct BuildingCompletion;
struct BuildingProduction;
struct BuildingWork;
struct BuildRequest;
struct CityYields;
struct DistrictWork;
struct PillageEffects;
struct ProductionDiagnostics;
struct ProductionRules;
struct ProjectProduction;
struct UnitTraining;

struct DistrictBuildingModifier {
    std::int32_t district;
    std::int32_t percent;
    bool operator==(const DistrictBuildingModifier&) const = default;
};

enum class ProductionOwnerTurn { invalid, inactive, active };

struct CityUnitModifier {
    std::int32_t production_q8 = 0;
    std::int32_t formation_discount_q8 = 0;
    std::int32_t extra_copies = 0;
};

struct ConstructionOptions {
    bool ignore_tech = false, ignore_civic = false, ignore_buildings = false;
    bool use_replacement = false;
};

struct ConstructionResults : GameCore::Requirements::Results {
    bool missing_building = false;
};

struct ZoningOptions {
    bool ignore_tech = false, ignore_civic = false, ignore_placement = false;
};

using ZoningResults = GameCore::Requirements::Results;

struct ProgressUpdateParameters {
    std::int32_t amount_q8 = 0;
    std::int32_t progress_q8 = 0;
    std::int32_t multiplier_q8 = 256;
    std::string type;
    // Linux XP2 RVA 0x285f560
    ProgressUpdateParameters() = default;

    public:
        // XP2 declaration 0x285f5d0
        void Destruct();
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
    std::function<void(const GameCore::City::BuildQueueNode&)> release_reservation{};
    std::array<std::function<bool()>, 4> new_front{}; // ProductionKind order
    std::function<void(QueueChange)> report{};
    std::function<void(std::int32_t index)> report_removed{}; // 0x2b00ae42
    std::function<void()> choose_production{};
    // Bound handlers replace the generic front and reservation callbacks for their categories.
    const UnitTraining* units = nullptr;
    GameCore::City::Districts* districts = nullptr;
    ProjectProduction* projects = nullptr;
    const BuildingProduction* buildings = nullptr;
    std::function<void(std::int32_t index)> report_inserted{}; // 0xd3a03c77 with index
    std::function<ProductionRules(const GameCore::City::BuildQueueNode&)> rules_for{};
    const PillageEffects* pillage = nullptr;
};

struct ProductionCatalogSizes {
    std::size_t buildings, units, districts, projects, features;
};

}

namespace GameCore::City {

struct BuildQueue {
    std::vector<BuildQueueNode> entries;
    [[nodiscard]] const std::vector<BuildQueueNode>& GetQueue() const noexcept;
    [[nodiscard]] std::vector<BuildQueueNode>& GetQueue() noexcept;
    [[nodiscard]] bool IsEmpty() const noexcept;
    [[nodiscard]] bool IsEmpty() noexcept;
    [[nodiscard]] const BuildQueueNode* Front() const noexcept;
    [[nodiscard]] BuildQueueNode* Front() noexcept;
    std::vector<std::int32_t> units_q8;
    std::vector<std::int32_t> buildings_q8;
    std::vector<std::int16_t> construction_plots;  // Building index, -1 if absent.
    std::vector<std::int32_t> districts_q8;
    std::vector<std::int32_t> projects_q8;
    std::vector<Simulation::DistrictBuildingModifier> district_building_modifiers;
    std::int32_t overflow_q8 = 0;
    std::int32_t salvage_q8 = 0;
    std::uint32_t previous_type_hash = 0;
    bool pending_front = false;
    bool ignore_strategic_resources = false;
    Simulation::QueueEffects effects{};
    std::vector<Simulation::CityUnitModifier> unit_modifiers{};
    std::vector<std::int16_t> zoning_plots{};
    // One Q8 factor per definition, initialized to 256 when loading the catalog.
    std::vector<std::int32_t> building_multipliers_q8{}, district_multipliers_q8{}, project_multipliers_q8{};
    std::vector<std::int32_t> district_feature_multipliers_q8{};
    std::int32_t wonder_q8 = 256, river_wonder_q8 = 256, river_district_q8 = 256;
    std::int32_t building_q8 = 256, non_wonder_q8 = 256, city_unit_q8 = 256, district_q8 = 256;
    std::int32_t adjacent_city_river_building_q8 = 256, adjacent_city_river_district_q8 = 256;
    std::int32_t strategic_resource_modifier_q8 = 0;

    Instance* parent = nullptr;
    Simulation::PurchaseYield production_yield = Simulation::PurchaseYield::production;

    // Linux XP2 RVA 0x284d2a0
    BuildQueue() = default;
    bool Write(std::ostream&, const BuildQueueNode&, const Simulation::ProductionStream&) const;
    bool Read(std::istream&, BuildQueueNode&, const Simulation::ProductionStream&);
    void Reset(Simulation::ProductionCatalogSizes);
    void Initialize(Instance&, Simulation::PurchaseYield, Simulation::ProductionCatalogSizes);
    [[nodiscard]] const Instance& GetCity() const;
    [[nodiscard]] Instance& EditCity();
    void DoFoundCity();
    void RemoveAllIncompleteBuildings();
    void CopyFromOperationNode(BuildQueueNode&, const GameCore::City::Operations::Operation&);
    void ApplyZoningFeatureMultiplier(const GameCore::Map::IInstance::Plot&, std::int32_t& result_q8) const;
    [[nodiscard]] static bool MatchesDistrictRepair(std::int32_t type, const Simulation::DistrictWork* excluded,
        const Simulation::DistrictWork& candidate);
    [[nodiscard]] std::int32_t GetZoningPlot(std::int32_t index) const noexcept;
    void SetZoningPlot(std::int32_t index, std::int32_t plot) noexcept;
    [[nodiscard]] bool HasDistrictBeenPlaced(std::int32_t index) const noexcept;
    [[nodiscard]] std::int32_t GetDistrictConstructionPlot(std::int32_t index) const;
    [[nodiscard]] bool IsZoningPlotRiver(std::int32_t index) const;
    [[nodiscard]] std::int32_t IsZoningPlotValidAdjacentNaturalWonder(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetAdjacentCityRiverDistrictProductionMultiplier() const;
    [[nodiscard]] std::int32_t GetAdjacentCityRiverDistrictProductionMultiplierCalculated(
        std::int32_t index, std::int32_t fallback_plot = -1) const;
    [[nodiscard]] std::int32_t GetDistrictProductionCost(std::int32_t index, std::int32_t feature = -1) const;
    [[nodiscard]] std::int32_t GetDistrictProductionMultiplier(std::int32_t index) const;
    void SetDistrictPercentComplete(std::int32_t index, std::int32_t percent);
    void RemoveDistrictProgress(const Simulation::DistrictWork* district);
    void RemoveDistrictBuildings(const Simulation::DistrictWork*);
    void RemoveDistrictDependentBuildings(std::int32_t district);
    [[nodiscard]] std::int32_t GetRequiredDistrict(std::int32_t building) const;
    [[nodiscard]] std::int32_t PillageRepairPercent() const;
    std::int32_t OnDistrictPillagedStateChanged(const Simulation::DistrictWork* district);
    [[nodiscard]] bool CanZone(std::int32_t index, std::int32_t plot, bool preview = false,
        Simulation::ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] bool CanZoneFront(std::int32_t index, std::int32_t plot,
        Simulation::ZoningResults* results = nullptr, Simulation::ZoningOptions options = {}) const;
    bool SetDistrictPlacement(const Simulation::DistrictWork&, Simulation::PlotCoord) const;
    bool SetDistrictPlacement(const Simulation::DistrictWork&, std::int32_t x, std::int32_t y) const;
    bool OnNewFrontDistrict();
    void RepairDistrict(Simulation::DistrictWork& district);
    bool PreCreateCanalConnection(std::int32_t index, std::int32_t plot, std::int32_t connection);
    bool PreCreateDistrict(std::int32_t index, std::int32_t plot);
    bool CreateDistrict(std::int32_t index, std::int32_t plot, std::int32_t percent);
    bool PostCreateDistrict(std::int32_t index, std::int32_t plot, bool report);
    void UpdateDistrictProgress(const BuildQueueNode& node, const Simulation::ProductionRules& rules,
        Simulation::ProgressUpdateParameters& update);
    bool CheckIfDistrictFinished(const Simulation::ProductionRules& rules, Simulation::BuildProgressStatus& status);

    [[nodiscard]] std::int32_t GetProjectProductionCost(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetProjectProductionMultiplier(std::int32_t index) const;
    [[nodiscard]] bool CanAdvance(std::int32_t index, bool queued = true, bool preview = false,
        Simulation::ProductionDiagnostics* = nullptr) const;
    bool OnNewFrontProject();
    bool PostCreateProject(std::int32_t index);
    void UpdateProjectProgress(const BuildQueueNode& node, const Simulation::ProductionRules& rules,
        Simulation::ProgressUpdateParameters& update);
    bool CheckIfProjectFinished(const Simulation::ProductionRules& rules, Simulation::BuildProgressStatus& status);

    void ChangeProductionModifier(BuildingTypes index, int percent);
    void ChangeProductionModifier(DistrictTypes index, int percent);
    void ChangeProductionModifier(ProjectTypes index, int percent);
    void ChangeDistrictProductionModifier(std::int32_t percent) noexcept;
    void ChangeRiverDistrictProductionModifier(std::int32_t percent) noexcept;
    void ChangeRiverWonderProductionModifier(std::int32_t percent) noexcept;
    void ChangeWonderProductionModifier(std::int32_t percent) noexcept;
    void ChangeBuildingProductionModifier(std::int32_t percent) noexcept;
    void ChangeBuildingNonWonderProductionModifier(std::int32_t percent) noexcept;
    void ChangeCityUnitProductionModifier(std::int32_t percent) noexcept;
    void ChangeAdjacentCityRiverBuildingProductionModifier(std::int32_t percent) noexcept;
    void ChangeAdjacentCityRiverDistrictProductionModifier(std::int32_t percent) noexcept;
    void ChangeDistrictAdjacentNaturalWonderProductionModifier(int percent, FeatureTypes feature);
    [[nodiscard]] std::int32_t GetBuildingProductionMultiplier(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetBuildingNonWonderProductionModifier() const noexcept;
    [[nodiscard]] std::int32_t GetAdjacentCityRiverBuildingProductionMultiplier() const noexcept;
    [[nodiscard]] std::int32_t GetCityUnitProductionModifier() const noexcept;
    [[nodiscard]] std::int32_t GetDistrictProductionModifier() const noexcept;
    [[nodiscard]] std::int32_t GetBuildingProductionModifier() const noexcept;
    [[nodiscard]] std::int32_t GetAdjacentCityRiverBuildingProductionMultiplierCalculated(std::int32_t index) const;

    void ChangeProductionModifier(UnitTypes index, int percent);
    void ChangeCorpsArmiesProductionDiscount(UnitTypes index, int percent);
    void ChangeStrategicResourceRequirementModifier(std::int32_t percent) noexcept;
    void ChangeExtraUnitCopy(std::int32_t index, std::int32_t delta) noexcept;
    void ChangeExtraUnitCopyTag(std::string tag, std::int32_t delta);
    [[nodiscard]] std::int32_t GetExtraUnitCopy(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetUnitProductionMultiplier(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetUnitResourceCost(std::int32_t index, std::int32_t formation) const;
    [[nodiscard]] std::int32_t GetUnitCorpsProductionCost(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetUnitArmyProductionCost(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetUnitProductionCost(std::int32_t index, std::int32_t formation) const;
    [[nodiscard]] std::int32_t GetCorpsArmiesProductionDiscount(std::int32_t index) const;
    [[nodiscard]] bool IsValidDomainForUnit(std::int32_t index) const;
    [[nodiscard]] bool CanTrain(std::int32_t index, std::int32_t formation, bool queued,
        bool skip_stock_check = false, bool preview = false, bool ignore_prerequisites = false,
        Simulation::ProductionDiagnostics* = nullptr) const;
    bool OnNewFrontUnit();
    void RemoveReservedResources(const BuildQueueNode* node);
    [[nodiscard]] bool CanProduce(const GameCore::City::Operations::Manager&, std::uint32_t hash, bool preview, std::int32_t plot,
        Simulation::ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] bool CanProduce(const GameCore::City::Operations::Manager&, const Simulation::BuildRequest&, bool preview,
        Simulation::ProductionDiagnostics* = nullptr) const;
    bool AddOrder(const Simulation::BuildRequest&);
    // Local convenience wrapper for insertion mode 2.
    bool AddFrontOrder(BuildQueueNode node);
    bool AddOrder(BuildQueueNode node, Simulation::BuildInsertMode mode, std::int32_t index = -1, std::int32_t source = -1);
    void Remove(Simulation::BuildInsertMode mode, std::int32_t index = -1);
    void RemoveAll();
    void UpdateUnitProgress(const BuildQueueNode& node, const Simulation::ProductionRules& rules,
        Simulation::ProgressUpdateParameters& update);
    bool CheckIfUnitFinished(const Simulation::ProductionRules& rules, Simulation::BuildProgressStatus& status);
    bool CheckIfBuildFinished(const Simulation::ProductionRules& rules, Simulation::BuildProgressStatus& status,
        const Simulation::BuildingCompletion* completion = nullptr);

    [[nodiscard]] std::int32_t GetBuildingProductionCost(std::int32_t index, std::int32_t feature = -1,
        std::int32_t resource = -1) const;
    [[nodiscard]] std::int32_t GetCurrentProductionBuilding() const noexcept;
    [[nodiscard]] bool CanIgnoreStrategicResourceRequirements() const noexcept;
    void SetIgnoreStrategicResourceRequirements(bool value) noexcept;
    [[nodiscard]] bool HasBuildingBeenPlaced(std::int32_t index) const noexcept;
    [[nodiscard]] bool CanConstruct(std::int32_t index, Simulation::ConstructionResults&, bool queued = false,
        Simulation::ConstructionOptions options = {}) const;
    [[nodiscard]] bool CanConstruct(std::int32_t index, std::int32_t plot, bool preview = false,
        Simulation::ConstructionOptions options = {}, bool queued = false, Simulation::ProductionDiagnostics* = nullptr) const;
    bool OnNewFrontBuilding();
    bool CreateBuilding(std::int32_t index, std::int32_t plot, std::int32_t percent,
        bool replace, bool salvage);
    bool RemoveBuilding(std::int32_t index);
    bool JustRemoveBuilding(std::int32_t index, const Simulation::BuildingWork& work);
    bool PreCreateBuilding(std::int32_t index, std::int32_t requested_plot,
        const Simulation::ProductionRules& rules, const Simulation::BuildingCompletion& completion);
    void UpdateBuildingProgress(const BuildQueueNode& node, const Simulation::ProductionRules& rules,
        Simulation::ProgressUpdateParameters& update, const Simulation::BuildingCompletion* completion);
    [[nodiscard]] std::uint32_t GetSize() const noexcept;
    [[nodiscard]] const BuildQueueNode* GetAt(std::uint32_t index) const noexcept;
    void OnRemoveFrontEntry();
    void JustPopFront();
    void PopFront();
    bool OnNewFrontEntry();
    bool DoNewFrontCheck();
    void Clear();
    void CheckActiveProduction();
    void CheckProduction();

    [[nodiscard]] bool ProductionHashToOrderType(std::uint32_t key, Simulation::ProductionKind* kind, std::int32_t* index) const;
    [[nodiscard]] std::uint32_t NumEntries(std::uint32_t key) const;
    [[nodiscard]] std::int32_t GetProgress(std::uint32_t key) const;
    [[nodiscard]] bool HasProductionProgress(std::uint32_t key) const;
    [[nodiscard]] std::int32_t GetPercentComplete(std::uint32_t key) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(std::uint32_t key, std::uint32_t formation, const Simulation::CityYields&) const;
    [[nodiscard]] std::uint32_t NumEntries(Simulation::ProductionItem item) const noexcept;
    [[nodiscard]] bool IsBuildingQueued(std::int32_t index) const noexcept;
    [[nodiscard]] std::int32_t GetCurrentProduction(Simulation::ProductionKind kind) const noexcept;
    [[nodiscard]] std::int32_t GetCurrentProductionTypeModifier() const noexcept;
    [[nodiscard]] std::uint32_t GetCurrentProductionKind() const noexcept;
    [[nodiscard]] std::uint32_t GetPreviousProductionTypeHash() const noexcept;
    [[nodiscard]] std::int32_t GetCurrentBuildProgress() const;  // raw Q8
    [[nodiscard]] std::int32_t GetCurrentBuildProgressRequired() const;
    [[nodiscard]] std::int32_t GetProgress(Simulation::ProductionItem item) const;  // whole
    [[nodiscard]] bool HasProductionProgress(Simulation::ProductionItem item) const;
    [[nodiscard]] std::int32_t GetPercentComplete(Simulation::ProductionItem item, std::int32_t cost) const;
    void SetBuildingPercentComplete(std::int32_t index, std::int32_t cost, std::int32_t percent);
    void SetDistrictPercentComplete(std::int32_t index, std::int32_t cost, std::int32_t percent);

    void AddDistrictBuildingModifier(DistrictTypes district, int percent);
    void RemoveDistrictBuildingModifier(DistrictTypes district, int percent);
    [[nodiscard]] std::int32_t GetTotalDistrictBuildingModifier(std::int32_t district) const noexcept;

    [[nodiscard]] std::int32_t GetTurnsLeft(Simulation::ProductionItem item, const Simulation::ProductionRules& rules,
        std::int32_t yield_q8, std::int32_t adjustment_q8 = 0, std::int32_t feature = -1,
        std::int32_t force_plot = -1) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(const Simulation::ProductionRules& rules, std::int32_t yield_q8) const;

    using FeatureOverride = std::pair<std::int32_t, std::int32_t>; // District, feature
    std::vector<FeatureOverride> valid_district_features{};
    void SetModifierValidFeatureDistricts(std::int32_t district, std::int32_t feature);
    void RemoveModifierValidFeatureDistricts(std::int32_t district, std::int32_t feature);
    [[nodiscard]] std::vector<FeatureOverride> GetModifierValidFeatureDistricts() const;
    [[nodiscard]] bool GetValidFeatureForDistrict(std::int32_t district, std::int32_t feature) const;
    std::vector<bool> valid_wonder_features{};
    std::vector<std::int32_t> wonder_feature_multipliers_q8{};
    void SetModifierValidFeatureWonders(std::int32_t feature, bool valid);
    [[nodiscard]] bool GetValidFeatureForWonder(std::int32_t feature) const noexcept;
    void ChangeWonderAdjacentNaturalWonderProductionModifier(int percent, FeatureTypes feature);
    [[nodiscard]] bool IsConstructionPlotRiver(std::int32_t index) const;
    [[nodiscard]] std::int32_t IsConstructionPlotValidAdjacentNaturalWonder(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetConstructionPlot(std::int32_t index) const noexcept;
    void SetConstructionPlot(std::int32_t index, std::int32_t plot) noexcept;
    bool PostCreateBuilding(std::int32_t index, std::int32_t plot, const Simulation::BuildingCompletion& completion);
    bool CheckIfBuildingFinished(const BuildQueueNode* node, const Simulation::ProductionRules& rules,
        Simulation::BuildProgressStatus& status, const Simulation::BuildingCompletion* completion = nullptr);
    bool CheckIfBuildingFinished(const Simulation::ProductionRules& rules, Simulation::BuildProgressStatus& status,
        const Simulation::BuildingCompletion* completion = nullptr);

    [[nodiscard]] Simulation::ProductionRules CurrentProductionRules() const;

    // True means an order completed. Bound districts and projects supply costs
    // and hashes. Unbound categories retain the resolved arithmetic path.
    bool AddProgress(const Simulation::ProductionRules& rules, std::int32_t amount_q8,
        std::int32_t base_q8, bool allow_overflow, const Simulation::BuildingCompletion* completion = nullptr);
    bool AddProgress(const Simulation::ProductionRules& rules, std::int32_t amount_q8,
        const Simulation::BuildingCompletion* completion = nullptr);
    bool FinishProgress(const Simulation::ProductionRules& rules, const Simulation::BuildingCompletion* completion = nullptr);
    bool AddSalvageProgress(const Simulation::ProductionRules& rules, std::int32_t amount_q8,
        Simulation::ProductionOwnerTurn owner_turn, const Simulation::BuildingCompletion* completion = nullptr);
    bool DoBuilds(const Simulation::ProductionRules& rules, const Simulation::BuildYields& yields,
        const Simulation::BuildingCompletion* completion = nullptr);
    bool DoTurnActivate(const Simulation::ProductionRules& rules, const Simulation::BuildYields& yields,
        const Simulation::BuildingCompletion* completion = nullptr);
    bool DoTurnActivate(const Simulation::ProductionRules& rules, std::int32_t yield_q8, std::int32_t base_q8,
        const Simulation::BuildingCompletion* completion = nullptr);
    void ClearOverflow() noexcept;

public:
    // XP2 declaration 0x285ce10
    void RestoreVisualState();
    void RestoreVisibility();
    // XP2 declaration 0x285ce30
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    unsigned int GetConstructionLocationListSize() const;
    unsigned int GetConstructionLocationList(short* buffer, unsigned capacity) const;
    unsigned int GetUnitListSize() const;
    void GetUnitsProgress(int* buffer, unsigned capacity) const;
    void GetUnitsCost(int* buffer, unsigned capacity) const;
    void GetUnitsCorpsCost(int* buffer, unsigned capacity) const;
    void GetUnitsArmyCost(int* buffer, unsigned capacity) const;
    void GetUnitsResourceCost(int* buffer, unsigned capacity) const;
    void GetUnitsCorpsResourceCost(int* buffer, unsigned capacity) const;
    void GetUnitsArmyResourceCost(int* buffer, unsigned capacity) const;
    unsigned int GetBuildingListSize() const;
    void GetBuildingsProgress(int* buffer, unsigned capacity) const;
    void GetBuildingsCost(int* buffer, unsigned capacity) const;
    unsigned int GetDistrictListSize() const;
    void GetDistrictsProgress(int* buffer, unsigned capacity) const;
    void GetDistrictsCost(int* buffer, unsigned capacity) const;
    unsigned int GetProjectListSize() const;
    void GetProjectsProgress(int* buffer, unsigned capacity) const;
    void GetProjectsCost(int* buffer, unsigned capacity) const;
};

} // namespace GameCore::City
