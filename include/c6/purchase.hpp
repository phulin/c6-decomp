#pragma once

#include "c6/city_commands.hpp"
#include "c6/religion.hpp"
#include "c6/treasury.hpp"

namespace c6 {
namespace found_city { struct World; }
namespace governors { struct Governors; struct Instance; }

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

    // Base and XP1 resource access use civilization level and global minima.
    bool level_ignores_strategic = false;
    std::int32_t minimum_anywhere = 2, minimum_with_district = 1;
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
    // City queues borrow their record's modifiers. Standalone queues may supply a binding.
    static CityGold* QueueGold(CityBuildQueue&) noexcept;
    CityGold* gold = QueueGold(queue);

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

} // namespace c6

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Commands::Purchase
namespace GameCore::City::Commands {
class Purchase : public GameCore::City::Commands::BaseHandler {
public:
    // XP2 declaration 0x281dc80
    virtual ~Purchase();  // virtual slot 0
    // XP2 declaration 0x281c900
    static void Register();
    // XP2 declaration 0x281c930
    static GameCore::City::Commands::Purchase * Create();
private:
    struct ClassParameters;
public:
    // XP2 declaration 0x281c970
    Purchase();
    // XP2 declaration 0x281d580
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;  // virtual slot 6
    // XP2 declaration 0x281dca0
    virtual GameCore::City::Commands::Purchase::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 8
    // XP2 declaration 0x281dcb0
    virtual const GameCore::City::Commands::Purchase::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 9
    // XP2 declaration 0x281d600
    virtual void SetParameters(GameCore::BuildingTypes eBuildingType, GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 11
    // XP2 declaration 0x281d660
    virtual void SetParameters(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 13
    // XP2 declaration 0x281d710
    static bool MakeRequest(GameCore::BuildingTypes eBuildingType, GameCore::City::Commands::Request * pkRequest);
    // XP2 declaration 0x281d880
    static bool MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, GameCore::City::Commands::Request * pkRequest);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Commands::XP1::Purchase
namespace GameCore::City::Commands::XP1 {
class Purchase : public GameCore::City::Commands::Purchase {
public:
    // XP2 declaration 0x2821540
    virtual ~Purchase();  // virtual slot 0
    // XP2 declaration 0x2820660
    static void Register();
    // XP2 declaration 0x2820690
    static GameCore::City::Commands::XP1::Purchase * Create();
private:
    struct ClassParameters;
public:
    // XP2 declaration 0x2820700
    Purchase();
    // XP2 declaration 0x28212b0
    virtual void SetParameters(GameCore::DistrictTypes eDistrictType, GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 16
    // XP2 declaration 0x28212d0
    virtual void SetParameters(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation, GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2821300
    static bool MakeRequest(GameCore::DistrictTypes eDistrictType, GameCore::City::Commands::Request * pkRequest);
    // XP2 declaration 0x28213b0
    static bool MakeRequest(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation, GameCore::City::Commands::Request * pkRequest);
    // XP2 declaration 0x2705d50
    virtual GameCore::City::Commands::XP1::Purchase::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 8
    // XP2 declaration 0x2705d60  stock game-access
    virtual const GameCore::City::Commands::XP1::Purchase::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 9
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Commands::XP2::Purchase
namespace GameCore::City::Commands::XP2 {
class Purchase : public GameCore::City::Commands::XP1::Purchase {
public:
    // XP2 declaration 0x2705d10
    virtual ~Purchase();  // virtual slot 0
    // XP2 declaration 0x2704f60
    static GameCore::City::Commands::XP2::Purchase * Create();
    // XP2 declaration 0x2704fd0
    Purchase();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Gold
namespace GameCore::City {
class Gold {
public:
    // No separate body
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x28887b0
    int GetPurchaseCostByHash(GameCore::YieldTypes ePurchaseYield, GameCore::HashID itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    // No separate body
    void SetUnitCostModifier(GameCore::UnitTypes, int);
    // No separate body
    void SetBuildingCostModifier(GameCore::BuildingTypes, int);
    // No separate body
    void SetDistrictCostModifier(GameCore::DistrictTypes, int);
    // XP2 declaration 0x2888360
    bool IsUnitFaithPurchaseEnabled(GameCore::HashID itemHash) const;
    // XP2 declaration 0x28882b0
    bool IsBuildingFaithPurchaseEnabled(GameCore::HashID itemHash) const;
    // No separate body
    void SetPlotCostModifier(int);
    // XP2 declaration 0x2888fc0
    bool CanPlaceUnitByHash(GameCore::HashID hID) const;
    // XP2 declaration 0x28890c0
    AutoVariableString toString() const;
private:
    GameCore::ParentPtr<GameCore::City::Instance> m_pCity;  // offset 0x0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_aiUnitCostModifier;  // offset 0x8
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_aiBuildingCostModifier;  // offset 0x20
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_aiUnitFaithPurchaseEnabled;  // offset 0x38
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_aiBuildingFaithPurchaseEnabled;  // offset 0x50
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_aiDistrictCostModifier;  // offset 0x68
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_aiPlotCostTerrainModifier;  // offset 0x80
    int m_iPlotCostModifier;  // offset 0x98
    int m_iSiphonedGold;  // offset 0x9c
    bool m_bCanPurchaseDistricts;  // offset 0xa0
    int m_iGoldFromCitizens;  // offset 0xa4
};
}
#endif // XP2 scaffold
