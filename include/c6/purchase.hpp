#pragma once

#include "c6/production.hpp"
#include "c6/religion.hpp"
#include "c6/treasury.hpp"

namespace c6 {
namespace found_city { struct World; }
namespace governors { struct Governors; struct Instance; }

// Decoded city command. Production kinds 0, 1 and 2 share Build's item,
// formation and location. There are no insertion fields on this path.
struct PurchaseRequest {
    std::optional<BuildQueueNode> parameters{};
    PurchaseYield yield = PurchaseYield::none;
    // Kind 4 carries a coordinate even when invalid. It has no production node.
    std::optional<PlotCoord> plot{};
    void SetPlot(PlotCoord location);
    void SetBuilding(std::int32_t index, std::int32_t plot, PurchaseYield);
    void SetUnit(std::int32_t index, std::int32_t formation, std::int32_t plot, PurchaseYield);
};

// Bind one city, its owner and the current turn's faith inputs. The three
// modifier lists are indexed by definition. Empty lists mean all zeroes.
struct CityPurchase {
    CityBuildQueue& queue;
    std::uint32_t city;
    Treasury& treasury;
    religion::PlayerReligion& owner;
    const religion::FaithInputs& faith;
    religion::FaithEffects& faith_effects;

    std::vector<std::int32_t> unit_discount{}, building_discount{}, district_discount{};
    // Owner bonuses 0x7530bd65 and 0xc25143f9, in percentage points.
    std::int32_t gold_bonus = 0, faith_bonus = 0;
    std::int32_t majority_religion = -1;
    std::function<bool(std::int32_t religion, std::int32_t building)> enabled_by_religion{};
    std::function<std::int32_t(std::int32_t religion)> founder_discount{};

    bool purchase_districts = false;
    const governors::Governors* governors = nullptr;
    std::function<std::int32_t(const governors::Instance&)> faith_district_grants{};

    std::int32_t center = -1;
    bool center_allows_domain_zero = false;
    std::function<bool(std::int32_t unit)> hero_at_holy_site{};
    // Resolve the placement layer for the requested unit and return the
    // resident types in native order. Missing occupancy data rejects placement.
    std::function<std::span<const std::int32_t>(std::int32_t plot, std::int32_t unit)> units_at{};
    std::function<bool(std::int32_t unit, std::int32_t resident)> blocks_placement{};
    std::function<void(std::uint32_t unit_id)> finish_moves{};
    std::function<void(ProductionItem)> report{}; // City event 0x418bc436.
    std::function<void()> base_start{}; // Local command completion.

    // The territory owns the city record, plots, research graphs and speed.
    found_city::World* territory = nullptr;
    bool plot_purchase_enabled = false; // Capability 0x44f5fe2a.
    std::int32_t plot_cost_modifier = 0;
    std::vector<std::int32_t> terrain_modifiers{};
    std::function<void(PlotCoord)> plot_report{}; // Event 0x418bc436 / 0x77d19dc2.
    std::function<void(const Map::Plot&)> plot_signal{}; // Game +0x10e0.

    void ChangePlotCostModifier(std::int32_t delta) noexcept;
    void ChangePlotCostTerrainModifier(std::int32_t terrain, std::int32_t delta);
    [[nodiscard]] std::int32_t GetPlotCostModifier() const noexcept;
    [[nodiscard]] std::int32_t GetPlotCostTerrainModifier(std::int32_t terrain) const;
    [[nodiscard]] std::int32_t GetPlotPurchaseCost(PlotCoord, bool ignore_adjacency = false) const;
    void CheckOwningCity(const Map::Plot*, bool& found) const;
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
    [[nodiscard]] bool GetCanFaithPurchaseDistricts(const governors::Instance&) const;
    [[nodiscard]] bool CanPlaceAtLocation(std::int32_t unit, std::int32_t plot) const;
    [[nodiscard]] bool CanPlaceUnit(std::int32_t unit) const;

    [[nodiscard]] bool CanStart(const PurchaseRequest&, bool preview = false,
        std::vector<std::uint32_t>* plot_results = nullptr) const;
    // These native handlers do not repeat CanStart. Their local result tells
    // whether creation succeeded. Failure can retain debits and reports.
    bool Start(const PurchaseRequest&) const;
    bool StartXP1(const PurchaseRequest&) const;
    [[nodiscard]] bool UpdatesEndTurnBlockingState() const noexcept;
};

// Commands have different activation gates from queued city operations.
// Only the purchase handler is bound here. Null means unregistered.
struct CityCommandManager {
    const Processor& turns;
    const CityPurchase* purchase;
    bool paused = false;
    bool MakePlot(PlotCoord, PurchaseRequest&) const;
    bool MakeBuilding(std::int32_t index, std::int32_t plot, PurchaseYield, PurchaseRequest&) const;
    bool MakeUnit(std::int32_t index, std::int32_t formation, std::int32_t plot,
        PurchaseYield, PurchaseRequest&) const;
    [[nodiscard]] bool CanStart(const PurchaseRequest&, bool preview = false,
        std::vector<std::uint32_t>* plot_results = nullptr) const;
    bool Start(const PurchaseRequest&) const;
    // Local convenience for callers that have not yet validated the request.
    bool Execute(const PurchaseRequest& request) const {
        return CanStart(request) && Start(request);
    }
};

} // namespace c6
