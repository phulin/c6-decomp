#pragma once

#include "c6/attribute.hpp"
#include "c6/geometry.hpp"

#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace c6 {

namespace initialization { struct TreasuryStream; }

struct DistrictUpkeep {
    std::int32_t cost;
    bool present;  // HasDistrict(type, true, false)
    bool all_pillaged;
};

struct CityYields;
struct CityPurchase;
struct DistrictProduction;
namespace found_city { struct Record; }
namespace climate { struct Manager; }
namespace unit_lifetime { struct Manager; }
namespace stats { struct Stats; }
namespace score { struct Player; }

struct BuildingUpkeep {
    std::int32_t cost;
    std::int32_t per_tile = 0, per_sea_level = 0;
};

struct TrainingDefinition;
struct BuildingDefinition;
struct TagRepository;

struct GoldDefinitions {
    std::size_t units, buildings, districts, terrains;
};

struct CityGold {
    std::int32_t yield_q8 = 0;
    std::int32_t siphoned_gold = 0;  // Outstanding loss, in whole gold.
    std::span<const std::int32_t> building_costs{};
    std::span<const DistrictUpkeep> districts{};
    const CityYields* rates = nullptr;
    std::int32_t park_tourism = 0;

    // A bound record replaces building_costs. The district binding replaces
    // the presence and pillage flags but still uses the supplied costs.
    const found_city::Record* record = nullptr;
    std::span<const BuildingUpkeep> buildings{};
    const climate::Manager* climate = nullptr;
    const DistrictProduction* district_state = nullptr;
    std::vector<std::int32_t> unit_discount{}, building_discount{};
    std::vector<std::int32_t> unit_faith{}, building_faith{};
    std::vector<std::int32_t> district_discount{}, terrain_modifiers{};
    std::int32_t plot_cost_modifier = 0, gold_per_citizen = 0;
    bool purchase_districts = false;

    [[nodiscard]] static CityGold Construct() noexcept;
    ~CityGold();
    CityGold& operator=(const CityGold&);
    void Reset();
    void Initialize(const found_city::Record&, GoldDefinitions);
    void DoFoundCity();
    [[nodiscard]] const found_city::Record& GetCity() const;
    void ChangeUnitCostModifier(std::int32_t index, std::int32_t delta);
    void ChangeBuildingCostModifier(std::int32_t index, std::int32_t delta);
    void ChangeDistrictCostModifier(std::int32_t index, std::int32_t delta);
    void ChangeGoldFromCitizens(std::int32_t delta);
    void SetUnitFaithPurchaseByTag(const std::string&, bool enable,
        std::span<const TrainingDefinition>, const TagRepository&, bool heroes_active);
    void SetUnitFaithPurchaseEnabled(std::int32_t index, bool enable);
    void SetBuildingFaithPurchaseEnabled(std::int32_t index, bool enable);
    void SetBuildingFaithPurchaseByDistrict(std::int32_t district, bool enable,
        std::span<const BuildingDefinition>);
    [[nodiscard]] bool IsUnitFaithPurchaseEnabled(std::int32_t index) const;
    [[nodiscard]] bool IsBuildingFaithPurchaseEnabled(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetBuildingMaintenance(std::int32_t type) const;
    [[nodiscard]] std::int32_t GetSiphonedGold() const noexcept;
    void ChangeSiphonedGold(std::int32_t delta) noexcept;

#if 0 // XP2 scaffold
// GameCore::City::Gold
// Native 0x0: GameCore::ParentPtr<GameCore::City::Instance> m_pCity;
// Native 0x8: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_aiUnitCostModifier;
// Native 0x20: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_aiBuildingCostModifier;
// Native 0x38: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_aiUnitFaithPurchaseEnabled;
// Native 0x50: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_aiBuildingFaithPurchaseEnabled;
// Native 0x68: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_aiDistrictCostModifier;
// Native 0x80: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_aiPlotCostTerrainModifier;
// Native 0x98: int m_iPlotCostModifier;
// Native 0x9c: int m_iSiphonedGold;
// Native 0xa0: bool m_bCanPurchaseDistricts;
// Native 0xa4: int m_iGoldFromCitizens;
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
#endif // XP2 scaffold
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
    std::int32_t current_turn = 0;
    const stats::Stats* stats = nullptr; // replaces unit counts
    unit_lifetime::Manager* unit_manager = nullptr; // disband using units indexed by type
};

class Treasury {
public:
    explicit Treasury(std::int32_t player_id) noexcept;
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
    std::function<void(TreasuryNotice)> notify{};
    BankruptcyRules bankruptcy_rules{};
    [[nodiscard]] bool CanAffordUnit(std::uint32_t city, std::int32_t unit,
        std::int32_t formation, const CityPurchase&) const;
    [[nodiscard]] bool CanAffordBuilding(std::uint32_t city, std::int32_t building, const CityPurchase&) const;
    [[nodiscard]] bool CanAffordDistrict(std::uint32_t city, std::int32_t district, const CityPurchase&) const;
    [[nodiscard]] bool CanAffordPlot(std::uint32_t city, PlotCoord, const CityPurchase&) const;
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

    std::map<std::int32_t, std::int32_t> dispersal_gold_q8{};
    [[nodiscard]] std::int32_t GetGoldDispersalForImprovmenet(std::int32_t type) const;
    std::int32_t maintenance_discount_per_unit = 0;
    std::int32_t wmd_maintenance_modifier = 0;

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

    void ChangeGoldDiplomaticDeal(GoldDealKey key, bool add, const TreasuryInputs& inputs);
    [[nodiscard]] GameAttribute CalculateGoldYield(const TreasuryInputs& inputs) const;
    [[nodiscard]] std::int32_t GetGoldYield(const TreasuryInputs& inputs) const;
    std::int32_t CalculateGoldYieldExcludingTrade(const TreasuryInputs& inputs);
    // Calculate* returns Q8. Individual Get*Maintenance queries return whole gold.
    [[nodiscard]] static std::int32_t CalculateMaintenanceFromCities(std::span<const CityGold> cities,
        MaintenanceSteps* steps = nullptr);
    [[nodiscard]] std::int32_t CalculateUnitMaintenance(std::span<const UnitUpkeep> units,
        MaintenanceSteps* steps = nullptr, const stats::Stats* stats = nullptr) const;
    [[nodiscard]] std::int32_t CalculateWMDMaintenance(std::span<const WmdUpkeep> wmds,
        MaintenanceSteps* steps = nullptr) const;
    [[nodiscard]] std::int32_t CalculateBuildingMaintenance(std::span<const BuildingUpkeep> buildings,
        const stats::Stats&, std::span<const CityGold> cities, MaintenanceSteps* steps = nullptr) const;
    [[nodiscard]] std::int32_t CalculateDistrictMaintenance(std::span<const std::int32_t> costs,
        const score::Player&, MaintenanceSteps* steps = nullptr) const;
    [[nodiscard]] std::int32_t GetBuildingMaintenance(std::span<const BuildingUpkeep> buildings,
        const stats::Stats&, std::span<const CityGold> cities) const;
    [[nodiscard]] std::int32_t GetDistrictMaintenance(std::span<const std::int32_t> costs,
        const score::Player&) const;
    [[nodiscard]] std::int32_t GetUnitMaintenance(std::span<const UnitUpkeep> units,
        const stats::Stats* stats = nullptr) const;
    [[nodiscard]] std::int32_t GetWMDMaintenance(std::span<const WmdUpkeep> wmds) const;
    [[nodiscard]] GameAttribute CalculateTotalMaintenance(const TreasuryInputs& inputs,
        MaintenanceSteps* steps = nullptr) const;
    [[nodiscard]] std::int32_t GetTotalMaintenance(const TreasuryInputs& inputs) const;
    [[nodiscard]] static std::int32_t ApplySiphonLosses(std::span<CityGold> cities);

    // Candidates must follow player unit iteration order. Zero means no selection.
    [[nodiscard]] std::uint32_t SelectUnitToDisband(std::span<const DisbandCandidate> units) const;
    void DisbandUnit(unit_lifetime::Manager&, std::span<const UnitUpkeep> definitions) const;
    // An explicit handler overrides the live manager for each disband attempt.
    [[nodiscard]] std::int32_t ApplyBankruptcyPenalties(const std::function<void()>& disband = {});
    [[nodiscard]] std::int32_t DoTaxForGold(
        const TreasuryInputs& inputs, const std::function<void()>& disband = {});

private:
    friend struct initialization::TreasuryStream;
    std::int32_t player_id_;
    std::int32_t balance_q8_ = 0;
    std::int32_t rate_q8_ = 0;
    std::int32_t income_q8_ = 0;
    std::int32_t interest_percent_q8_ = 0;
    std::int32_t excluding_trade_q8_ = 0;
    std::int32_t bankruptcy_amenities_ = 0;
    std::int32_t upgrade_discount_ = 0, levied_upgrade_discount_ = 0;
    std::vector<GoldDealKey> deals_;

#if 0 // XP2 scaffold
// GameCore::Player::Treasury
public:
    // XP2 declaration 0x2b99a40
    ~Treasury();
    // No separate body
    GameCore::Player::Instance & EditPlayer();
#endif // XP2 scaffold
};

struct AdjustMultiplyTreasury {
    std::int32_t percent_q8 = 0;
    bool Initialize(std::optional<std::int32_t> amount_q8);
    bool Apply(Treasury&) const;
    bool Remove(Treasury&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustMultiplyTreasury
public:
    // XP2 declaration 0x2431f20
    virtual ~AdjustMultiplyTreasury();  // virtual slot 0
    // XP2 declaration 0x2491670
    AdjustMultiplyTreasury();
    // XP2 declaration 0x234dc20
    static const char * GetTypeName();
    // XP2 declaration 0x234dc30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerGoldInterestPercent {
    std::int32_t percent_q8 = 0;
    bool Initialize(std::optional<std::int32_t> amount_q8);
    bool Apply(Treasury&) const;
    bool Remove(Treasury&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerGoldInterestPercent
public:
    // XP2 declaration 0x24320e0
    virtual ~AdjustPlayerGoldInterestPercent();  // virtual slot 0
    // XP2 declaration 0x24961f0
    AdjustPlayerGoldInterestPercent();
    // XP2 declaration 0x234ea80
    static const char * GetTypeName();
    // XP2 declaration 0x234ea90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustGoldDispersal {
    std::int32_t improvement = -1, amount = 0;
    bool Initialize(std::int32_t type, std::optional<std::int32_t> amount_q8);
    bool Apply(Treasury&) const;
    bool Remove(Treasury&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGoldDispersal
public:
    // XP2 declaration 0x2431da0
    virtual ~AdjustGoldDispersal();  // virtual slot 0
    // XP2 declaration 0x248d580
    AdjustGoldDispersal();
    // XP2 declaration 0x234cd20
    static const char * GetTypeName();
    // XP2 declaration 0x234cd30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitMaintenanceDiscount {
    std::int32_t amount = 0;
    bool Initialize(std::optional<std::int32_t> amount_q8);
    bool Apply(Treasury&) const;
    bool Remove(Treasury&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMaintenanceDiscount
public:
    // XP2 declaration 0x24332b0
    virtual ~AdjustUnitMaintenanceDiscount();  // virtual slot 0
    // XP2 declaration 0x24c08c0
    AdjustUnitMaintenanceDiscount();
    // XP2 declaration 0x2359520
    static const char * GetTypeName();
    // XP2 declaration 0x2359530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustWMDMaintenanceModifier {
    std::int32_t amount = 0;
    bool Initialize(std::optional<std::int32_t> amount_q8);
    bool Apply(Treasury&) const;
    bool Remove(Treasury&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWMDMaintenanceModifier
public:
    // XP2 declaration 0x2436680
    virtual ~AdjustWMDMaintenanceModifier();  // virtual slot 0
    // XP2 declaration 0x25973b0
    AdjustWMDMaintenanceModifier();
    // XP2 declaration 0x23a9e70
    static const char * GetTypeName();
    // XP2 declaration 0x23a9e80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerUnitUpgradeDiscountPercent {
    std::int32_t amount = 0;
    bool Initialize(std::optional<std::int32_t> amount_q8);
    bool Apply(Treasury&) const;
    bool Remove(Treasury&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent
public:
    // XP2 declaration 0x24325d0
    virtual ~AdjustPlayerUnitUpgradeDiscountPercent();  // virtual slot 0
    // XP2 declaration 0x24a2780
    AdjustPlayerUnitUpgradeDiscountPercent();
    // XP2 declaration 0x2351e80
    static const char * GetTypeName();
    // XP2 declaration 0x2351e90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerLeviedUnitUpgradeDiscountPercent {
    std::int32_t amount = 0;
    bool Initialize(std::optional<std::int32_t> amount_q8);
    bool Apply(Treasury&) const;
    bool Remove(Treasury&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent
public:
    // XP2 declaration 0x2437ea0
    virtual ~AdjustPlayerLeviedUnitUpgradeDiscountPercent();  // virtual slot 0
    // XP2 declaration 0x2600af0
    AdjustPlayerLeviedUnitUpgradeDiscountPercent();
    // XP2 declaration 0x23d3d40
    static const char * GetTypeName();
    // XP2 declaration 0x23d3d50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

}  // namespace c6

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2be2dd0
// DWARF Rules_Economic.cpp:63; GameCore::Rules::Economic::Get()
GameCore::Rules::Economic::Instance & GameCore::Rules::Economic::Get();
#endif // XP2 scaffold: outside stock declarations
