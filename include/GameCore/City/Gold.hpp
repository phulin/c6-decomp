#pragma once

#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Treasury.hpp"

namespace Simulation::CityCommandRequests { struct Parameters; struct Purchase; }
namespace Simulation::Religion { struct FaithInputs; struct FaithEffects; }
namespace GameCore::City { struct Placement; }
namespace GameCore::Player { struct Governors; }
namespace GameCore::Governor { struct Instance; }

namespace Simulation {

// Bind one city, its owner and the current turn's faith inputs. The three
// modifier lists are indexed by definition. Empty lists mean all zeroes.
struct CityPurchase {
    static void SetBuildingParameters(std::int32_t index, CityCommandRequests::Parameters* parameters);
    static void SetUnitParameters(std::int32_t index, std::int32_t formation, CityCommandRequests::Parameters* parameters);
    static void SetDistrictParameters(std::int32_t index, CityCommandRequests::Parameters* parameters);
    static void SetDistrictParameters(std::int32_t index, const PlotCoord& location, CityCommandRequests::Parameters* parameters);
    static const CityCommandRequests::Purchase* GetParameters(const CityCommandRequests::Parameters*);
    static CityCommandRequests::Purchase* EditParameters(CityCommandRequests::Parameters*);
    GameCore::City::BuildQueue& queue;
    std::uint32_t city;
    GameCore::Player::Treasury& treasury;
    GameCore::Player::Religion& owner;
    const Simulation::Religion::FaithInputs& faith;
    Simulation::Religion::FaithEffects& faith_effects;

    std::vector<std::int32_t> unit_discount{}, building_discount{}, district_discount{};
    // Owner bonuses 0x7530bd65 and 0xc25143f9, in percentage points.
    std::int32_t gold_bonus = 0, faith_bonus = 0;
    std::int32_t majority_religion = -1;
    std::function<bool(std::int32_t religion, std::int32_t building)> enabled_by_religion{};
    std::function<std::int32_t(std::int32_t religion)> founder_discount{};

    // Base and XP1 resource access use civilization level and global minima.
    bool level_ignores_strategic = false;
    std::int32_t minimum_anywhere = 2, minimum_with_district = 1;
    bool purchase_districts = false;
    const GameCore::Player::Governors* governors = nullptr;
    std::function<std::int32_t(const GameCore::Governor::Instance&)> faith_district_grants{};

    std::int32_t center = -1;
    // Resolve the placement layer for the requested unit and return the
    // resident types in native order. Missing occupancy data rejects placement.
    std::function<std::span<const std::int32_t>(std::int32_t plot, std::int32_t unit)> units_at{};
    std::function<bool(std::int32_t unit, std::int32_t resident)> blocks_placement{};
    std::function<void(std::uint32_t unit_id)> finish_moves{};
    std::function<void(ProductionItem)> report{}; // City event 0x418bc436.
    std::function<void()> base_start{}; // Local command completion.

    // The territory owns the city record, plots, research graphs and speed.
    GameCore::City::Placement* territory = nullptr;
    bool plot_purchase_enabled = false; // Capability 0x44f5fe2a.
    std::int32_t plot_cost_modifier = 0;
    std::vector<std::int32_t> terrain_modifiers{};
    std::function<void(PlotCoord)> plot_report{}; // Event 0x418bc436 / 0x77d19dc2.
    std::function<void(const GameCore::Map::IInstance::Plot&)> plot_signal{}; // Game +0x10e0.
    // City queues borrow their record's modifiers. Standalone queues may supply a binding.
    static GameCore::City::Gold* QueueGold(GameCore::City::BuildQueue&) noexcept;
    GameCore::City::Gold* gold = QueueGold(queue);

    void ChangePlotCostModifier(std::int32_t delta) noexcept;
    void ChangePlotCostTerrainModifier(std::int32_t terrain, std::int32_t delta);
    [[nodiscard]] std::int32_t GetPlotCostModifier() const noexcept;
    [[nodiscard]] std::int32_t GetPlotCostTerrainModifier(std::int32_t terrain) const;
    [[nodiscard]] std::int32_t GetPlotPurchaseCost(PlotCoord, bool ignore_adjacency = false) const;
    void CheckOwningCity(const GameCore::Map::IInstance::Plot*, bool& found) const;
    [[nodiscard]] std::vector<std::uint32_t> GetPurchasablePlots() const;
    // Optional output corresponds to typed result key 0x7341ab55.
    [[nodiscard]] bool CanPurchasePlots(std::vector<std::uint32_t>* results = nullptr) const;

    [[nodiscard]] static std::int32_t CalculatePurchaseCostFromProductionCost(
        std::int32_t cost, PurchaseYield yield) noexcept;
    [[nodiscard]] std::int32_t GetUnitCostModifier(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetBuildingCostModifier(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetDistrictCostModifier(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetUnitPurchaseCost(PurchaseYield, std::int32_t index,
        std::int32_t formation) const;
    [[nodiscard]] std::int32_t GetBuildingPurchaseCost(PurchaseYield, std::int32_t index) const;
    [[nodiscard]] std::int32_t GetDistrictPurchaseCost(PurchaseYield, std::int32_t index) const;
    void SetCanPurchaseDistricts(bool value) noexcept;
    [[nodiscard]] bool CanPurchaseDistricts() const noexcept;
    [[nodiscard]] bool GetCanFaithPurchaseDistricts(const GameCore::Governor::Instance&) const;
    [[nodiscard]] bool CanPlaceAtLocation(std::int32_t unit, std::int32_t plot) const;
    [[nodiscard]] bool CanPlaceUnit(std::int32_t unit) const;

    [[nodiscard]] bool CanAccessResourceForUnitPurchase(std::int32_t domain, std::int32_t resource,
        ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] bool CanStartBase(const PurchaseRequest&, bool preview = false,
        std::vector<std::uint32_t>* plot_results = nullptr, ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] bool CanStartXP1(const PurchaseRequest&, bool preview = false,
        std::vector<std::uint32_t>* plot_results = nullptr, ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] bool CanStart(const PurchaseRequest&, bool preview = false,
        std::vector<std::uint32_t>* plot_results = nullptr, ProductionDiagnostics* = nullptr) const;
    // These native handlers do not repeat CanStart. Their local result tells
    // whether creation succeeded. Failure can retain debits and reports.
    bool StartBase(const PurchaseRequest&, const CityCommandContext* = nullptr) const;
    bool StartXP1(const PurchaseRequest&, const CityCommandContext* = nullptr) const;
    bool Start(const PurchaseRequest&, const CityCommandContext* = nullptr) const;
    [[nodiscard]] bool UpdatesEndTurnBlockingState() const noexcept;
};

} // namespace Simulation
