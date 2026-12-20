#pragma once

#include "FAutoArchive.hpp"
#include "GameCore/ParentPtr.hpp"
#include "Types/Vector.hpp"
#include "FixedPointT.hpp"
#include "XP2/Types.hpp"

#include "TrackedAttributes.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/GameCoreTypes.hpp"

#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace Simulation {

namespace Initialization { struct TreasuryStream; }

struct DistrictUpkeep {
    std::int32_t cost;
    bool present;  // HasDistrict(type, true, false)
    bool all_pillaged;
};

struct CityYields;
struct CityPurchase;
}

namespace GameCore::Map::Improvement { struct Builder; }

namespace GameCore::City {

struct Districts;

struct Instance;

} // namespace GameCore::City

namespace GameCore::Game::Climate { struct Manager; }
namespace GameCore::Unit { struct Manager; }
namespace GameCore::Player { struct Stats; }

namespace Simulation {
namespace Score { struct Player; }

struct BuildingUpkeep {
    std::int32_t cost;
    std::int32_t per_tile = 0, per_sea_level = 0;
};

struct TrainingDefinition;
struct BuildingDefinition;
}

namespace GameCore::Tag { struct Repository; }

namespace Simulation {

struct GoldDefinitions {
    std::size_t units, buildings, districts, terrains;
};

// Optional values for the scalar tail left unwritten by the XP2 temporary.
struct GoldResetScalars {
    std::int32_t plot_cost_modifier = 0, siphoned_gold = 0;
    bool purchase_districts = false;
    std::int32_t gold_per_citizen = 0;
};

}

namespace GameCore::City {

struct Gold {
    std::int32_t yield_q8 = 0;
    std::int32_t siphoned_gold = 0;  // Outstanding loss, in whole gold.
    std::span<const std::int32_t> building_costs{};
    std::span<const Simulation::DistrictUpkeep> districts{};
    const Simulation::CityYields* rates = nullptr;
    std::int32_t park_tourism = 0;

    // A bound record replaces building_costs. The district binding replaces
    // the presence and pillage flags but still uses the supplied costs.
    const Instance* record = nullptr;
    std::span<const Simulation::BuildingUpkeep> buildings{};
    const GameCore::Game::Climate::Manager* climate = nullptr;
    const Districts* district_state = nullptr;
    std::vector<std::int32_t> unit_discount{}, building_discount{};
    std::vector<std::int32_t> unit_faith{}, building_faith{};
    std::vector<std::int32_t> district_discount{}, terrain_modifiers{};
    std::int32_t plot_cost_modifier = 0, gold_per_citizen = 0;
    bool purchase_districts = false;

    void SetCanPurchaseDistricts(bool);
    [[nodiscard]] bool CanPurchaseDistricts() const;
    [[nodiscard]] static Gold Construct() noexcept;
    ~Gold();
    Gold& operator=(const Gold&);
    void Reset(Simulation::GoldResetScalars = {});
    void Initialize(const Instance&, Simulation::GoldDefinitions);
    void DoFoundCity();
    [[nodiscard]] const Instance& GetCity() const;
    [[nodiscard]] std::int32_t GetPlotPurchaseCost(Simulation::PlotCoord, bool ignoreAdjacency,
        const Instance& city, const GameCore::Map::Improvement::Builder& world) const;
    void ChangeUnitCostModifier(std::int32_t index, std::int32_t delta);
    void ChangeBuildingCostModifier(std::int32_t index, std::int32_t delta);
    void ChangeDistrictCostModifier(std::int32_t index, std::int32_t delta);
    void ChangePlotCostModifier(std::int32_t delta) noexcept;
    void ChangeGoldFromCitizens(std::int32_t delta);
    void ChangePlotCostTerrainModifier(TerrainTypes terrain, int delta);
    void SetUnitFaithPurchaseByTag(std::string& tag, bool enable);
    void SetUnitFaithPurchaseEnabled(std::int32_t index, bool enable);
    void SetBuildingFaithPurchaseEnabled(std::int32_t index, bool enable);
    void SetBuildingFaithPurchaseByDistrict(DistrictTypes district, bool enable);
    [[nodiscard]] bool IsUnitFaithPurchaseEnabled(std::int32_t index) const;
    [[nodiscard]] bool IsBuildingFaithPurchaseEnabled(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetBuildingMaintenance(std::int32_t type) const;
    [[nodiscard]] std::int32_t GetSiphonedGold() const noexcept;
    void ChangeSiphonedGold(std::int32_t delta) noexcept;

    [[nodiscard]] bool IsBuildingFaithPurchaseEnabled(BuildingTypes building) const;
    [[nodiscard]] bool IsUnitFaithPurchaseEnabled(UnitTypes unit) const;
    [[nodiscard]] bool IsBuildingFaithPurchaseEnabled(HashID itemHash) const;
    [[nodiscard]] bool IsUnitFaithPurchaseEnabled(HashID itemHash) const;
    [[nodiscard]] int GetDistrictCostModifier(DistrictTypes) const;
    [[nodiscard]] int GetBuildingCostModifier(BuildingTypes) const;
    [[nodiscard]] int GetUnitCostModifier(UnitTypes) const;
    [[nodiscard]] int GetUnitPurchaseCost(YieldTypes, UnitTypes, MilitaryFormationTypes) const;
    [[nodiscard]] int GetBuildingPurchaseCost(YieldTypes, BuildingTypes) const;
    [[nodiscard]] int GetDistrictPurchaseCost(YieldTypes, DistrictTypes) const;
    [[nodiscard]] int GetPurchaseCostByHash(YieldTypes, HashID, MilitaryFormationTypes) const;
    [[nodiscard]] bool CanPlaceAtLocation(UnitTypes, const PlotCoord&) const;
    [[nodiscard]] bool CanPlaceUnit(UnitTypes) const;
    [[nodiscard]] bool CanPlaceUnitByHash(HashID hID) const;

    // XP2 declaration 0x28890c0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace Simulation {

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
    std::int32_t duration = 0, enacted_turn = 0;
};

// Nonzero steps in definition, city or deal order, without localization.
struct MaintenanceStep {
    enum class Source { cities, units, wmds, deals, city, unit, wmd, deal, building, district };
    Source source;
    std::int32_t amount_q8;
    std::int32_t index = -1; // definition or city position, or the receiving player
    std::int32_t cost = 0, discount = 0, count = 0, formation = -1;
    GoldDealKey deal{};
    std::int32_t turns_left = 0;
    std::vector<MaintenanceStep> details{};
    bool operator==(const MaintenanceStep&) const = default;
};
using MaintenanceSteps = std::vector<MaintenanceStep>;

struct TreasuryNotice {
    enum class Type : std::uint32_t { bankruptcy = 0x6de806ec, disband = 0x4d7a243b };
    Type type;
    std::int32_t player;
    PlotCoord location = PlotCoord::Default();
    std::int32_t unit_type = -1;
};

struct BankruptcyRules {
    std::int32_t amenity_line = 0, amenity_interval = -10;
    std::int32_t disband_line = -10, disband_interval = -10;
};

// Resolved inputs for one player's turn. Each cost and count is per definition.
struct TreasuryInputs {
    bool gold_enabled = true;
    bool in_anarchy = false;
    std::span<GameCore::City::Gold> cities{};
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
    std::int32_t current_turn = 0;
    const GameCore::Player::Stats* stats = nullptr; // replaces unit counts
    GameCore::Unit::Manager* unit_manager = nullptr; // disband using units indexed by type
};

}

namespace GameCore::Player {

struct Instance;

class Treasury {
public:
    explicit Treasury(std::int32_t player_id, Simulation::ArchiveSync* sync = nullptr);
    explicit Treasury(Instance&, Simulation::ArchiveSync* sync = nullptr);
    void Initialize(Instance&);
    void Initialize(std::int32_t player_id, bool participant);
    void Reset();
    void Uninitialize();
    [[nodiscard]] std::int32_t GetPlayer() const noexcept;
    std::uint32_t archive_id = UINT32_MAX;

    [[nodiscard]] std::int32_t GetGoldBalance() const noexcept;
    void SetGoldBalance(std::int32_t balance_q8);
    void ChangeGoldBalance(std::int32_t delta_q8);
    void MultiplyGoldBalance(std::int32_t percent_q8);
    std::function<void(std::int32_t player)> gold_report{}; // Event 0x20f2116e.
    std::function<void(std::int32_t player, std::int32_t whole)> gold_signal{}; // Game +0x9f0.
    std::function<void(Simulation::TreasuryNotice)> notify{};
    Simulation::BankruptcyRules bankruptcy_rules{};
    [[nodiscard]] bool CanAffordUnit(std::uint32_t city, std::int32_t unit,
        std::int32_t formation, const Simulation::CityPurchase&) const;
    [[nodiscard]] bool CanAffordBuilding(std::uint32_t city, std::int32_t building, const Simulation::CityPurchase&) const;
    [[nodiscard]] bool CanAffordDistrict(std::uint32_t city, std::int32_t district, const Simulation::CityPurchase&) const;
    [[nodiscard]] bool CanAffordPlot(std::uint32_t city, Simulation::PlotCoord, const Simulation::CityPurchase&) const;
    // An absent quote represents an unavailable city.
    [[nodiscard]] bool CanAfford(std::optional<std::int32_t> city_quote) const noexcept;
    [[nodiscard]] std::int32_t GetGoldRateChange() const noexcept;
    void ChangeGoldRateChange(std::int32_t delta_q8);
    void SetGoldRateChange(std::int32_t rate_q8);
    [[nodiscard]] std::int32_t GetGoldInterestPercent() const noexcept;
    void ChangeGoldInterestPercent(std::int32_t delta_q8) noexcept;
    [[nodiscard]] std::int32_t GetLastIncome() const noexcept;
    [[nodiscard]] std::int32_t GetLastIncomeExcludingTrade() const noexcept;
    [[nodiscard]] std::int32_t GetBankruptcyAmenities() const noexcept;

    [[nodiscard]] std::int32_t GetGoldDispersalForImprovmenet(std::int32_t type) const;
    void ChangeGoldDispersalForImprovement(std::int32_t type, std::int32_t delta_q8);
    [[nodiscard]] std::int32_t GetMaintDiscountPerUnit() const noexcept;
    void SetMaintDiscountPerUnit(std::int32_t value) noexcept;
    void ChangeMaintDiscountPerUnit(std::int32_t delta) noexcept;
    [[nodiscard]] std::int32_t GetMaintDiscountPerWMDModifier() const noexcept;
    void ChangeMaintDiscountPerWMDModifier(std::int32_t delta) noexcept;
    [[nodiscard]] std::int32_t GetUnitUpgradeDiscountPercent() const noexcept;
    void SetUnitUpgradeDiscountPercent(std::int32_t value) noexcept;
    void ChangeUnitUpgradeDiscountPercent(std::int32_t delta) noexcept;
    [[nodiscard]] std::int32_t GetLeviedUnitUpgradeDiscountPercent() const noexcept;
    void SetLeviedUnitUpgradeDiscountPercent(std::int32_t value) noexcept;
    void ChangeLeviedUnitUpgradeDiscountPercent(std::int32_t delta) noexcept;

    void ChangeGoldDiplomaticDeal(Simulation::GoldDealKey key, bool add, const Simulation::TreasuryInputs& inputs);
    [[nodiscard]] Simulation::GameAttribute CalculateGoldYield(const Simulation::TreasuryInputs& inputs) const;
    [[nodiscard]] std::int32_t GetGoldYield(const Simulation::TreasuryInputs& inputs) const;
    std::int32_t CalculateGoldYieldExcludingTrade(const Simulation::TreasuryInputs& inputs);
    // Calculate* returns Q8. Individual Get*Maintenance queries return whole gold.
    [[nodiscard]] static std::int32_t CalculateMaintenanceFromCities(std::span<const GameCore::City::Gold> cities,
        Simulation::MaintenanceSteps* steps = nullptr);
    [[nodiscard]] std::int32_t CalculateUnitMaintenance(std::span<const Simulation::UnitUpkeep> units,
        Simulation::MaintenanceSteps* steps = nullptr, const Stats* stats = nullptr) const;
    [[nodiscard]] std::int32_t CalculateWMDMaintenance(std::span<const Simulation::WmdUpkeep> wmds,
        Simulation::MaintenanceSteps* steps = nullptr) const;
    [[nodiscard]] std::int32_t CalculateBuildingMaintenance(std::span<const Simulation::BuildingUpkeep> buildings,
        const Stats&, std::span<const GameCore::City::Gold> cities, Simulation::MaintenanceSteps* steps = nullptr) const;
    [[nodiscard]] std::int32_t CalculateDistrictMaintenance(std::span<const std::int32_t> costs,
        const Simulation::Score::Player&, Simulation::MaintenanceSteps* steps = nullptr) const;
    [[nodiscard]] std::int32_t GetBuildingMaintenance(std::span<const Simulation::BuildingUpkeep> buildings,
        const Stats&, std::span<const GameCore::City::Gold> cities) const;
    [[nodiscard]] std::int32_t GetDistrictMaintenance(std::span<const std::int32_t> costs,
        const Simulation::Score::Player&) const;
    [[nodiscard]] std::int32_t GetUnitMaintenance(std::span<const Simulation::UnitUpkeep> units,
        const Stats* stats = nullptr) const;
    [[nodiscard]] std::int32_t GetWMDMaintenance(std::span<const Simulation::WmdUpkeep> wmds) const;
    [[nodiscard]] Simulation::GameAttribute CalculateTotalMaintenance(const Simulation::TreasuryInputs& inputs,
        Simulation::MaintenanceSteps* steps = nullptr) const;
    [[nodiscard]] std::int32_t GetTotalMaintenance(const Simulation::TreasuryInputs& inputs) const;
    [[nodiscard]] static std::int32_t ApplySiphonLosses(std::span<GameCore::City::Gold> cities);

    // Candidates must follow player unit iteration order. Zero means no selection.
    [[nodiscard]] std::uint32_t SelectUnitToDisband(std::span<const Simulation::DisbandCandidate> units) const;
    void DisbandUnit(GameCore::Unit::Manager&, std::span<const Simulation::UnitUpkeep> definitions) const;
    // An explicit handler overrides the live manager for each disband attempt.
    [[nodiscard]] std::int32_t ApplyBankruptcyPenalties(const std::function<void()>& disband = {});
    [[nodiscard]] std::int32_t DoTaxForGold(
        const Simulation::TreasuryInputs& inputs, const std::function<void()>& disband = {});

private:
    friend struct Simulation::Initialization::TreasuryStream;
    // Standalone scenarios can supply just the player ID.
    std::int32_t player_id_;
    FAutoArchiveClassContainer<Treasury> m_syncArchive;
    ParentPtr<Instance> m_pPlayer;
    using Dispersal = ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>;
    using Deals = ::Types::Vector<Simulation::GoldDealKey, ::Types::LinearAlloc::Default<1, 0>>;
    FAutoVariable<FixedPointT<8>, Treasury> m_xGoldBalance{"m_xGoldBalance", m_syncArchive};
    FAutoVariable<FixedPointT<8>, Treasury> m_xGoldRateChange{"m_xGoldRateChange", m_syncArchive};
    FAutoVariable<FixedPointT<8>, Treasury> m_xCachedNetIncome{"m_xCachedNetIncome", m_syncArchive};
    FAutoVariable<FixedPointT<8>, Treasury> m_xGoldInterestPercent{"m_xGoldInterestPercent", m_syncArchive};
    FAutoVariable<FixedPointT<8>, Treasury> m_xCachedNetIncomeExcludingTrade{"m_xCachedNetIncomeExcludingTrade", m_syncArchive};
    FAutoVariable<int, Treasury> m_iBankruptcyAmenities{"m_iBankruptcyAmenities", m_syncArchive};
    FAutoVariable<int, Treasury> m_iMaintDiscountPerUnit{"m_iMaintDiscountPerUnit", m_syncArchive};
    FAutoVariable<int, Treasury> m_iUnitUpgradeDiscountPercent{"m_iUnitUpgradeDiscountPercent", m_syncArchive};
    FAutoVariable<int, Treasury> m_iMaintDiscountPerWMDModifier{"m_iMaintDiscountPerWMDModifier", m_syncArchive};
    FAutoVariable<int, Treasury> m_iLeviedUnitUpgradeDiscountPercent{"m_iLeviedUnitUpgradeDiscountPercent", m_syncArchive};
    FAutoVariable<Dispersal, Treasury> m_axGoldDispersalChange{"m_axGoldDispersalChange", m_syncArchive};
    FAutoVariable<Deals, Treasury> m_aiGoldDiplomaticDeals{"m_aiGoldDiplomaticDeals", m_syncArchive};

    // Stream loads bypass gameplay reports and retain the archive bindings.
    template<class T>
    static T& StreamValue(FAutoVariable<T, Treasury>& field) { return field.m_value; }
    template<class T>
    static const T& StreamValue(const FAutoVariable<T, Treasury>& field) { return field.m_value; }

public:
    // XP2 declaration 0x2b99a40
    ~Treasury();
};

} // namespace GameCore::Player
