#pragma once

#include "c6/geometry.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <optional>
#include <span>
#include <vector>

namespace c6 {

enum class Happiness : std::int32_t {
    None = -1, Revolt, Unrest, Unhappy, Displeased, Content, Happy, Ecstatic
};

class Economic {
public:
    explicit constexpr Economic(std::int32_t speed_percent, bool amenities_enabled = true) noexcept
        : speed_percent_(speed_percent), amenities_enabled_(amenities_enabled) {}

    [[nodiscard]] constexpr bool AmenitiesEnabled() const noexcept { return amenities_enabled_; }

    // Threshold and consumption count whole food.
    [[nodiscard]] std::int32_t GetGrowthThreshold(std::int32_t population) const;
    [[nodiscard]] std::int32_t AdjustForGameSpeed(std::int32_t value_q8) const;
    [[nodiscard]] std::int32_t GetFoodConsumption(std::int32_t population) const;
    [[nodiscard]] std::int32_t GetHousingSurplusReduction(std::int64_t housing_surplus) const;
    [[nodiscard]] std::int32_t GetAmenitiesNeeded(std::int32_t population) const;
    [[nodiscard]] Happiness GetHappinessFromSurplusAmenities(std::int32_t surplus) const noexcept;
    // This result is a signed percentage in Q8. +10% is 2560.
    [[nodiscard]] std::int32_t GetHappinessGrowthModifier(Happiness happiness) const noexcept;

private:
    std::int32_t speed_percent_;
    bool amenities_enabled_;
};

struct City;
struct CityBuildQueue;
namespace initialization { struct Configuration; }
class PlayerResources;
class Treasury;
namespace found_city { struct Plot; struct Record; }
namespace appeal { struct Instance; }
namespace plot_yield { struct CityState; struct Plot; struct Resource; struct Rules; }
namespace religion { struct CityReligion; }

struct GrowthRates {
    const initialization::Configuration& configuration;
    std::span<const std::int32_t> rates; // GrowthRate in StartEras collection order.

    [[nodiscard]] const std::int32_t* FindStartEra(std::uint32_t key) const;
    [[nodiscard]] std::int32_t GetGrowthRate() const;

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>
public:
    // XP2 declaration 0x22474c0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> &&);
    // XP2 declaration 0x2247e90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a50d0
    void clear();
    // XP2 declaration 0x23065c0
    void reserve(uint32_t count);
    // XP2 declaration 0x2306610
    void push_back(GameCore::Definition::StartEra * value);
    // XP2 declaration 0x231e520
    c6::GrowthRates::iterator begin();
    // XP2 declaration 0x2965050
    c6::GrowthRates::const_iterator begin() const;
    // No separate body
    c6::GrowthRates::const_iterator cbegin() const;
    // XP2 declaration 0x231e530
    c6::GrowthRates::iterator end();
    // XP2 declaration 0x2965060
    c6::GrowthRates::const_iterator end() const;
    // No separate body
    c6::GrowthRates::const_iterator cend() const;
    // XP2 declaration 0x29d4460  stock catalog-lookup
    const GameCore::Definition::StartEra * At(uint32_t index) const;
    // XP2 declaration 0x2291a60
    const GameCore::Definition::StartEra * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::StartEra * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2306600  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x29fb720  stock catalog-lookup
    uint32_t GetCount() const;
#endif // XP2 scaffold
};

// Borrowed query data. One row per building definition with local ownership
// and, for regional entertainment, all copies in the owner's cities.
struct DistrictWork;
struct RegionalBuilding {
    std::int32_t distance;
    std::int32_t extra_range = 0;
    std::int32_t extra_entertainment = 0;
    bool fully_powered = false;
    bool pillaged = false;
    bool present = true;
    bool has_district = true;
    const DistrictWork* instance = nullptr;
    [[nodiscard]] std::int32_t GetExtraRegionalRange() const noexcept;
    [[nodiscard]] std::int32_t GetExtraRegionalEntertainment() const noexcept;
};

// Whole-food rows and effects for a single local building type.
struct BuildingFood {
    std::int32_t base = 0;
    std::span<const std::int32_t> powered_changes{};
    std::int32_t per_era = 0;
    std::int32_t era_created = 0;
    std::int32_t adjustment = 0;
    std::int32_t feature = 0;  // Zero for a missing plot or feature.
    std::int32_t modifier_percent = 0;
    std::int32_t city_states = 0;
};

struct GrowthBuilding {
    std::int32_t housing = 0;
    std::int32_t entertainment = 0;
    bool present = false;
    bool pillaged = false;
    std::int32_t power_bonus = 0;
    std::int32_t regional_range = 0;
    std::span<const RegionalBuilding> regional_copies{};
    BuildingFood food{};
    [[nodiscard]] std::int32_t GetEntertainmentBonusWithPower() const noexcept;

#if 0 // XP2 scaffold
// GameCore::Definition::Building_XP2
public:
    // XP2 declaration 0x2227980
    GrowthBuilding();
    // XP2 declaration 0x22796d0
    // XP2 declaration 0x2279700
    virtual ~GrowthBuilding();  // virtual slot 0
    // No separate body
    GrowthBuilding(const GameCore::Definition::Building_XP2 &);
    // No separate body
    GrowthBuilding(GameCore::Definition::Building_XP2 &&);
    // No separate body
    GameCore::Definition::Building_XP2 & operator=(const GameCore::Definition::Building_XP2 &);
    // No separate body
    GameCore::Definition::Building_XP2 & operator=(GameCore::Definition::Building_XP2 &&);
    // XP2 declaration 0x2287b70
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22279e0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b2920
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20a3030  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b0b0
    const char * GetTypeName() const;
    // XP2 declaration 0x21d5410  stock definition
    bool IsBlocksCoastalFlooding() const;
    // XP2 declaration 0x22279f0
    void SetIsBlocksCoastalFlooding(bool blocksCoastalFlooding);
    // XP2 declaration 0x28696c0  stock definition
    bool IsBridge() const;
    // XP2 declaration 0x2227a00
    void SetIsBridge(bool bridge);
    // No separate body
    const char * GetBuildingType() const;
    // XP2 declaration 0x277ebc0  stock definition
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21ee370
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2a3e3f0  stock definition
    bool IsCanalWonder() const;
    // XP2 declaration 0x2227a10
    void SetIsCanalWonder(bool canalWonder);
    // XP2 declaration 0x285f830  stock definition
    int32 GetCostMultiplierPerSeaLevel() const;
    // XP2 declaration 0x2227a20
    void SetCostMultiplierPerSeaLevel(int32 costMultiplierPerSeaLevel);
    // XP2 declaration 0x285f820  stock definition
    int32 GetCostMultiplierPerTile() const;
    // XP2 declaration 0x2227a30
    void SetCostMultiplierPerTile(int32 costMultiplierPerTile);
    // XP2 declaration 0x2227a40
    void SetEntertainmentBonusWithPower(int32 entertainmentBonusWithPower);
    // XP2 declaration 0x242d240  stock definition
    bool IsNuclearReactor() const;
    // XP2 declaration 0x2227a50
    void SetIsNuclearReactor(bool nuclearReactor);
    // XP2 declaration 0x28e1190  stock definition
    bool IsPillage() const;
    // XP2 declaration 0x2227a60
    void SetIsPillage(bool pillage);
    // No separate body
    bool IsPreventsDrought() const;
    // XP2 declaration 0x2227a70
    void SetIsPreventsDrought(bool preventsDrought);
    // XP2 declaration 0x2dea3d0  stock definition
    bool IsPreventsFloods() const;
    // XP2 declaration 0x2227a80
    void SetIsPreventsFloods(bool preventsFloods);
    // XP2 declaration 0x21d5400  stock definition
    int32 GetRequiredPower() const;
    // XP2 declaration 0x2227a90
    void SetRequiredPower(int32 requiredPower);
    // No separate body
    const char * GetResourceTypeConvertedToPower() const;
    // XP2 declaration 0x21ee3b0
    void SetResourceTypeConvertedToPower(const char * resourceTypeConvertedToPower);
    // XP2 declaration 0x20a12b0
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2287b90
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x20a1270  stock definition
    const GameCore::Definition::Resource * GetResourceTypeConvertedToPowerReference() const;
    // XP2 declaration 0x2287bc0
    void SetResourceTypeConvertedToPowerReference(const GameCore::Definition::Resource * resourceTypeConvertedToPowerReference);
    // XP2 declaration 0x231b080
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
};

struct WorkerCityID {
    std::int32_t owner;
    std::uint32_t id;
    bool operator==(const WorkerCityID&) const = default;
};

struct ImprovementHousingRule {
    std::int32_t housing;
    std::int32_t tiles_required;
    [[nodiscard]] std::int32_t GetHousing() const noexcept;
    [[nodiscard]] std::int32_t GetTilesRequired() const noexcept;
};

// Plot ownership comes from the city manager. Resources, improvements, pillage,
// cities and player visibility use the same map and layers as plot yields.
struct GrowthPlots {
    const found_city::Record& city;
    const plot_yield::Rules& rules;
    std::span<const found_city::Plot> plots;
    std::span<const ImprovementHousingRule> improvements{}; // By improvement type.

    [[nodiscard]] const found_city::Record& GetCity() const noexcept;
    [[nodiscard]] static WorkerCityID GetWorkingCity(const found_city::Plot& plot) noexcept;
    [[nodiscard]] const plot_yield::CityState* GetWorkingCity(PlotCoord location) const;
    [[nodiscard]] static std::int32_t GetResourceType(const plot_yield::Plot& plot) noexcept;
    [[nodiscard]] static std::uint32_t GetResourceClassTypeHash(const plot_yield::Resource& row) noexcept;
    [[nodiscard]] const plot_yield::Resource* FindResource(std::uint32_t key) const;
    [[nodiscard]] std::int32_t CountLocalResourceTypes(std::int32_t type, bool improved) const;

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>
public:
    // XP2 declaration 0x2247310
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> &&);
    // XP2 declaration 0x22481f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4500
    void clear();
    // XP2 declaration 0x22fcc80
    void reserve(uint32_t count);
    // XP2 declaration 0x22fccc0
    void push_back(GameCore::Definition::Resource * value);
    // XP2 declaration 0x231dd60
    c6::GrowthPlots::iterator begin();
    // XP2 declaration 0x1ffc5e0
    c6::GrowthPlots::const_iterator begin() const;
    // No separate body
    c6::GrowthPlots::const_iterator cbegin() const;
    // XP2 declaration 0x231dd70
    c6::GrowthPlots::iterator end();
    // XP2 declaration 0x1ffc5f0
    c6::GrowthPlots::const_iterator end() const;
    // No separate body
    c6::GrowthPlots::const_iterator cend() const;
    // XP2 declaration 0x1fe6ab0  stock catalog-lookup
    const GameCore::Definition::Resource * At(uint32_t index) const;
    // XP2 declaration 0x2283720
    const GameCore::Definition::Resource * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::Resource * Find(const char *) const;
    // XP2 declaration 0x2b74a20  stock catalog-lookup
    int32_t FindIndex(uint32_t uiHashOrIndex) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x1ff90b0  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x1fe3fa0  stock catalog-lookup
    uint32_t GetCount() const;
#endif // XP2 scaffold
};

struct AdjacentLuxuryVisitor {
    std::int32_t& count;
    const GrowthPlots& area;
    void operator()(const Map::Plot* plot) const;
};

struct ImprovementHousing {
    std::int32_t housing;
    std::int32_t tiles_required;
    bool working_city_matches;  // Both city ID and owner.
    bool pillaged = false;
};

struct AppealHousingChange {
    std::int32_t minimum;
    std::int32_t change;
};

struct DistrictHousing {
    std::int32_t housing;
    bool complete;
    bool pillaged;
    std::int32_t appeal = 0;
    std::span<const AppealHousingChange> changes{};
};

struct AdjacentDistrict {
    bool aqueduct = false;
    bool complete = false;
    bool pillaged = false;
};

struct HousingModifiers {
    std::int32_t water_adjustment = 0;
    std::int32_t building_adjustment = 0;
    std::int32_t improvement_adjustment = 0;
    std::int32_t district_adjustment = 0;
    std::int32_t civics = 0;
    std::int32_t great_people = 0;
    std::int32_t starting_era = 0;
    std::int32_t great_works = 0;
    std::int32_t no_fresh_water_housing = 0;
    bool operator==(const HousingModifiers&) const = default;
};

struct HousingSources : HousingModifiers {
    bool has_plot = true;
    bool fresh_water = false;
    bool coastal_land = false;
    bool owner_fresh_water_bonus = false;
    std::array<AdjacentDistrict, 6> adjacent{};
    std::span<const ImprovementHousing> improvements{};  // City plot order.
    std::span<const DistrictHousing> districts{};  // Per instance.
    std::int32_t housing_per_district = 0;
    std::int32_t district_count = 0;  // GetNumDistricts(true, true, false, true, true)
    const GrowthPlots* area = nullptr; // Overrides resolved improvement rows.

    [[nodiscard]] std::int32_t GetHousingFromCivics() const noexcept;
    [[nodiscard]] std::int32_t GetHousingFromGreatPeople() const noexcept;
    [[nodiscard]] std::int32_t GetHousingFromStartingEra() const noexcept;
    [[nodiscard]] std::int32_t GetHousingFromGreatWorks() const noexcept;
    [[nodiscard]] bool GetNoFreshWaterHousing() const noexcept;
    void ChangeHousingFromWaterModifier(std::int32_t delta) noexcept;
    void ChangeHousingFromBuildingsModifier(std::int32_t delta) noexcept;
    void ChangeHousingFromImprovementsModifier(std::int32_t delta) noexcept;
    void ChangeHousingFromDistrictsModifier(std::int32_t delta) noexcept;
    void ChangeHousingFromCivicsModifier(std::int32_t delta) noexcept;
    void ChangeHousingFromGreatPeopleModifier(std::int32_t delta) noexcept;
    void ChangeHousingFromGreatWorksModifier(std::int32_t delta) noexcept;
    void ChangeNoFreshWaterHousing(std::int32_t delta) noexcept;
};

struct DistrictEntertainment {
    std::int32_t entertainment;
    std::int32_t extra;
    bool present;  // HasDistrict(type, true, false)
    bool all_pillaged;
    const DistrictWork* instance = nullptr;
    [[nodiscard]] std::int32_t GetExtraEntertainment() const noexcept;
};

struct ProjectAmenities {
    std::optional<std::int32_t> while_active{};
    [[nodiscard]] std::optional<std::int32_t> GetAmenitiesWhileActive() const noexcept;

#if 0 // XP2 scaffold
// GameCore::Definition::Project
public:
    // XP2 declaration 0x2241fc0
    ProjectAmenities();
    // XP2 declaration 0x227eac0
    // XP2 declaration 0x227eba0
    virtual ~ProjectAmenities();  // virtual slot 0
    // No separate body
    ProjectAmenities(const GameCore::Definition::Project &);
    // No separate body
    ProjectAmenities(GameCore::Definition::Project &&);
    // No separate body
    GameCore::Definition::Project & operator=(const GameCore::Definition::Project &);
    // No separate body
    GameCore::Definition::Project & operator=(GameCore::Definition::Project &&);
    // XP2 declaration 0x210e3b0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22421d0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fe2770  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f1150
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1fe2840  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e2c50  stock catalog-id
    const char * GetTypeName() const;
    // No separate body
    const char * GetAdvisorType() const;
    // XP2 declaration 0x2205d80
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x22421e0
    void SetAmenitiesWhileActive(const GameCore::Optional<int> & amenitiesWhileActive);
    // XP2 declaration 0x20a0f90  stock definition
    int32 GetCost() const;
    // XP2 declaration 0x22421f0
    void SetCost(int32 cost);
    // No separate body
    const char * GetCostProgressionModel() const;
    // XP2 declaration 0x285f860  stock definition
    uint32 GetCostProgressionModelHash() const;
    // XP2 declaration 0x2205de0
    void SetCostProgressionModel(const char * costProgressionModel);
    // XP2 declaration 0x285f870  stock definition
    int32 GetCostProgressionParam1() const;
    // XP2 declaration 0x2242200
    void SetCostProgressionParam1(int32 costProgressionParam1);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x2205e20
    void SetDescription(const char * description);
    // XP2 declaration 0x1fe2780  stock definition
    GameCore::Optional<int> GetMaxPlayerInstances() const;
    // XP2 declaration 0x2242210
    void SetMaxPlayerInstances(const GameCore::Optional<int> & maxPlayerInstances);
    // XP2 declaration 0x277ea20
    const char * GetName() const;
    // XP2 declaration 0x2205e80
    void SetName(const char * name);
    // XP2 declaration 0x21d60e0  stock definition
    bool IsOuterDefenseRepair() const;
    // XP2 declaration 0x2242220
    void SetIsOuterDefenseRepair(bool outerDefenseRepair);
    // No separate body
    const char * GetPopupText() const;
    // XP2 declaration 0x2205ea0
    void SetPopupText(const char * popupText);
    // No separate body
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x2205f00
    void SetPrereqCivic(const char * prereqCivic);
    // No separate body
    const char * GetPrereqDistrict() const;
    // XP2 declaration 0x2205f70
    void SetPrereqDistrict(const char * prereqDistrict);
    // No separate body
    const char * GetPrereqResource() const;
    // XP2 declaration 0x2205fe0
    void SetPrereqResource(const char * prereqResource);
    // No separate body
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2206050
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x1fe4b30  stock definition
    const char * GetProjectType() const;
    // XP2 declaration 0x21d5fc0  stock definition
    uint32 GetProjectTypeHash() const;
    // XP2 declaration 0x22060c0
    void SetProjectType(const char * projectType);
    // No separate body
    const char * GetRequiredBuilding() const;
    // XP2 declaration 0x2206100
    void SetRequiredBuilding(const char * requiredBuilding);
    // XP2 declaration 0x29e1310  stock definition
    const char * GetShortName() const;
    // XP2 declaration 0x2206170
    void SetShortName(const char * shortName);
    // XP2 declaration 0x20a0f80  stock definition
    bool IsSpaceRace() const;
    // XP2 declaration 0x2242240
    void SetIsSpaceRace(bool spaceRace);
    // XP2 declaration 0x1fe2850  stock definition
    bool IsUnlocksFromEffect() const;
    // XP2 declaration 0x2242260
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // No separate body
    const char * GetVisualBuildingType() const;
    // XP2 declaration 0x2206190
    void SetVisualBuildingType(const char * visualBuildingType);
    // XP2 declaration 0x20a0fa0
    bool IsWMD() const;
    // XP2 declaration 0x2242280
    void SetIsWMD(bool wMD);
    // XP2 declaration 0x21d5fd0
    const GameCore::Definition::ProjectPrereqReferenceCollection & GetAntecedantProjectCollectionReference() const;
    // XP2 declaration 0x229aee0
    void SetAntecedantProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference);
    // XP2 declaration 0x21d6080  stock definition
    const GameCore::Definition::Project_GreatPersonPointReferenceCollection & GetGreatPersonPointsReference() const;
    // XP2 declaration 0x229b260
    void SetGreatPersonPointsReference(GameCore::Definition::Project_GreatPersonPointReferenceCollection && greatPersonPointsReference);
    // XP2 declaration 0x1fe28a0  stock definition
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x229b320
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x1fe28d0  stock definition
    const GameCore::Definition::District * GetPrereqDistrictReference() const;
    // XP2 declaration 0x229b350
    void SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference);
    // XP2 declaration 0x1fe28f0  stock definition
    const GameCore::Definition::ProjectPrereqReferenceCollection & GetPrereqProjectCollectionReference() const;
    // XP2 declaration 0x229b380
    void SetPrereqProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && prereqProjectCollectionReference);
    // XP2 declaration 0x21d5ff0  stock definition
    const GameCore::Definition::Resource * GetPrereqResourceReference() const;
    // XP2 declaration 0x229b3b0
    void SetPrereqResourceReference(const GameCore::Definition::Resource * prereqResourceReference);
    // XP2 declaration 0x1fe28c0  stock definition
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x229b3e0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x1fe28e0  stock definition
    const GameCore::Definition::Building * GetRequiredBuildingReference() const;
    // XP2 declaration 0x229b410
    void SetRequiredBuildingReference(const GameCore::Definition::Building * requiredBuildingReference);
    // XP2 declaration 0x285f7a0
    const GameCore::Definition::Building * GetVisualBuildingReference() const;
    // XP2 declaration 0x229b440
    void SetVisualBuildingReference(const GameCore::Definition::Building * visualBuildingReference);
    // XP2 declaration 0x285f750  stock definition
    const GameCore::Definition::Project_YieldConversionReferenceCollection & GetYieldConversionsCollectionReference() const;
    // XP2 declaration 0x229b730
    void SetYieldConversionsCollectionReference(GameCore::Definition::Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference);
    // XP2 declaration 0x231d560
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
};

// Owner's diplomacy rows. The same city can appear more than once.
struct CityWarWeariness {
    struct Entry {
        std::uint32_t city;
        std::int32_t amount;
    };
    std::vector<Entry> entries{};
    [[nodiscard]] std::int32_t GetCityWarWeariness(std::uint32_t city) const noexcept;
};

struct AmenityModifiers {
    std::int32_t entertainment_adjustment = 0;
    std::int32_t civics = 0;
    std::int32_t great_people = 0;
    std::int32_t city_states = 0;
    std::int32_t religion = 0;
    std::int32_t national_parks = 0;
    std::int32_t starting_era = 0;
    std::int32_t improvements = 0;
    std::int32_t governors = 0;
    std::int32_t districts = 0;
    std::int32_t natural_wonders = 0;
    std::int32_t traits = 0;
    std::int32_t add_per_adjacent_luxury = 0;
    std::int32_t per_qualifying_religion = 0;
    std::int32_t minimum_followers = 0;
    bool operator==(const AmenityModifiers&) const = default;
};

struct AmenitySources : AmenityModifiers {
    std::int32_t assigned_luxuries = 0;
    std::int32_t adjacent_luxury_plots = 0;
    std::int32_t extra_per_local_luxury = 0;
    std::span<const std::int32_t> local_luxury_counts{};  // Per luxury type.
    bool fully_powered = false;
    std::span<const DistrictEntertainment> district_entertainment{};  // Per type.
    const CityBuildQueue* queue = nullptr;
    std::span<const ProjectAmenities> projects{}; // By project index.
    std::span<const std::int32_t> followers{};  // Per religion.
    std::int32_t war_weariness = 0;
    std::int32_t bankruptcy = 0;

    // Optional live bindings replace the corresponding resolved numbers.
    const GrowthPlots* area = nullptr;
    std::uint32_t city_id = UINT32_MAX; // Owner's resources and diplomacy use the full ID.
    const PlayerResources* resources = nullptr;
    const CityWarWeariness* diplomacy = nullptr;
    const Treasury* treasury = nullptr;
    const religion::CityReligion* faith = nullptr;
    std::span<const std::int32_t> religion_types{}; // Definition order for faith.

    [[nodiscard]] std::int32_t GetAmenitiesFromEntertainmentModified() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromCivics() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromGreatPeople() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromCityStates() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromStartingEra() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromImprovements() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromNationalParks() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromGovernors() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromDistricts() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromNaturalWonders() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromTraits() const noexcept;
    [[nodiscard]] bool GetAddAmenityPerAdjacentLuxury() const noexcept;
    [[nodiscard]] std::int32_t GetExtraAmenityModifier() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromReligionAmenitiesFollowers() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromReligionMinimumFollowers() const noexcept;
    void ChangeAmenitiesFromEntertainmentModified(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromCivics(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromGreatPeople(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromCityStates(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromReligion(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromNationalParks(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromImprovements(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromGovernors(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromDistricts(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromNaturalWonders(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromTraits(std::int32_t delta) noexcept;
    void ChangeAddAmenityPerAdjacentLuxury(std::int32_t delta) noexcept;
    void ChangeExtraAmenityModifier(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromReligionAmenitiesFollowers(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromReligionMinimumFollowers(std::int32_t delta) noexcept;
};

struct PlotWorkers {
    std::int32_t ordinary = 0;
    std::int32_t forced = 0;
};

struct WorkerBuilding {
    std::optional<std::int32_t> slots{};  // Empty for missing definition or unset slots.
    bool pillaged = false;
};

struct WorkerPlot {
    PlotCoord location{};
    bool present = true;
    bool working_city_matches = true;
    bool wonder = false;
    bool impassable = false;
    std::int32_t owner = -1;
    bool owner_can_work_impassable = false;
    bool fallout = false;
    bool allowed_to_work_fallout = false;
    std::int32_t improvement = -1;
    std::int32_t improvement_owner = -1;
    std::optional<bool> improvement_workable{};  // Empty for missing definition.
    bool district = false;
    bool district_complete = false;
    bool district_pillaged = false;  // False for a missing instance.
    std::optional<std::int32_t> district_slots{};
    std::span<const WorkerBuilding> buildings{};  // At this plot.
};

struct WorkerYield {
    std::int32_t index;
    bool favored = false;
    bool disfavored = false;
};

struct OtherOwningCity {
    WorkerCityID city;
    [[nodiscard]] bool operator()(WorkerCityID owning_city) const noexcept;
};

enum class ImprovementWork : std::uint32_t { Started = 0x6461324a, Stopped = 0xb973bf06 };

// Borrowed for a single assignment. Plot indices are city indices, center first.
// Capacity uses owner yields in numeric index order. Scoring asks for player -1.
struct WorkerInputs {
    WorkerCityID city{};
    std::span<const WorkerPlot> plots{};
    std::span<const WorkerYield> yields{};  // All definitions in collection order.
    std::int32_t food_index = 0;
    std::int32_t gold_index = 2;
    std::int32_t normal_capacity = 1;
    // Bind both queries for assignment. Appeal and report subscribers are optional.
    std::function<std::int32_t()> food_surplus_q8{};
    std::function<std::int32_t(std::int32_t plot, std::int32_t yield, std::int32_t player)> get_yield{};
    std::function<void(std::int32_t plot, OtherOwningCity)> update_appeal{};
    std::function<void(WorkerCityID, PlotCoord, std::int32_t count, std::int32_t)> report_workers{};
    std::function<void(PlotCoord, ImprovementWork)> report_improvement{};
};

struct SimpleScoring {
    // A missing native plot pointer is represented by city index -1.
    std::int32_t plot = -1;
    std::int32_t food = 0;
    std::int32_t favored = 0;
    std::int32_t other = 0;

    // Linux XP2 RVA 0x28710a0
    SimpleScoring() noexcept = default;

    void Initialize(std::int32_t index, const WorkerInputs& inputs);
    [[nodiscard]] SimpleScoring operator+(const SimpleScoring& rhs) const noexcept;
    [[nodiscard]] bool operator>(const SimpleScoring& rhs) const noexcept;
    [[nodiscard]] bool Beats(const SimpleScoring& previous, std::int32_t deficit) const noexcept;
};

[[nodiscard]] std::size_t SelectWorkerCandidates(std::span<SimpleScoring> candidates,
    std::uint32_t available, std::int32_t deficit);

// Moves selected items to the prefix in traceback order and returns its length.
[[nodiscard]] std::size_t SelectWorkers(std::span<SimpleScoring> candidates,
    std::uint32_t available, std::int32_t deficit);

struct CityCitizens {
    std::vector<PlotWorkers> plots{};  // City index order, center first.
    std::int32_t unassigned = 0;
    std::int32_t assigned = 0;
    std::vector<WorkerYield> focus{};
    bool pending_post_load = false;
    const found_city::Record* parent = nullptr;

    // The in-place constructor keeps short, aggregate worker fixtures usable.
    void Construct(std::size_t yield_count);
    void Initialize(const found_city::Record*, std::size_t yield_count);
    void Initialize(const found_city::Record& city, std::size_t yield_count) {
        Initialize(&city, yield_count);
    }
    // The paired focus and plot vectors are destroyed in reverse declaration
    // order. The borrowed city has no teardown.
    // Linux XP2 RVA 0x286eb20
    ~CityCitizens() = default;
    CityCitizens& operator=(const CityCitizens&);
    void ResetVariable(std::size_t yield_count);
    void InitializePostLoad(appeal::Instance*);
    [[nodiscard]] const found_city::Record& GetCity() const;
    [[nodiscard]] std::int32_t GetNumUnassignedCitizens() const noexcept;

    [[nodiscard]] bool IsPlotWorked(const Map&, const PlotCoord&) const;
    [[nodiscard]] std::int32_t GetPlotWorkers(const Map&, const PlotCoord&) const;
    [[nodiscard]] bool IsPlotWorked(const Map&, const Map::Plot*) const;
    [[nodiscard]] std::int32_t GetPlotWorkers(const Map&, const Map::Plot*) const;
    [[nodiscard]] bool IsPlotForceWorked(const Map&, const Map::Plot*) const;
    [[nodiscard]] std::int32_t GetPlotForcedWorkers(const Map&, const Map::Plot*) const;
    [[nodiscard]] std::int32_t GetPlotIndexWorkers(std::int32_t index) const noexcept;
    [[nodiscard]] std::int32_t GetPlotForcedWorkers(std::int32_t index) const noexcept;
    [[nodiscard]] static std::int32_t GetPlotWorkerCapacity(
        std::int32_t index, const WorkerInputs& inputs);
    [[nodiscard]] static bool CanWork(std::int32_t index, const WorkerInputs& inputs);
    void SendPlotIndexWorkerChange(std::int32_t index, std::int32_t before,
        const WorkerInputs& inputs) const;
    // Supply the selected index and capacity. A non-null notify enables reports.
    void AssignCitizenToWorkPlot(std::int32_t index, std::int32_t capacity,
        bool use_unassigned = true, const WorkerInputs* notify = nullptr);
    void RemoveAllCitizenWorkers(const City& city, bool notify, const WorkerInputs& inputs);
    bool TryAssignAllWorkers(bool notify, const WorkerInputs& inputs);
    void ForceWorkerToPlot(std::int32_t index, const City& city, const WorkerInputs& inputs);
    void ReallocateCitizens(const City& city, const WorkerInputs& inputs);
    void AssignCitizens(const City& city, const WorkerInputs& inputs);
    void DoFoundCity(const City& city, const WorkerInputs& inputs);
    void ChangeNumCitizens(const City& city, std::int32_t delta, const WorkerInputs& inputs);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Citizens
public:
    // No separate body
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x286fd20
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

// No borrowed state is retained by City. The caller binds its citizen component
// and the external religion, signal and reporting subscribers for this step.
struct PopulationEffects {
    CityCitizens& citizens;
    WorkerInputs workers{};
    std::function<void(City&, std::int32_t delta)> religion{};
    std::function<void(const City&, std::int32_t delta)> signal{};
    std::function<void(WorkerCityID, std::int32_t population)> report_population{};
};

struct FoodSources {
    std::span<const std::int32_t> plot_food{};  // Whole food by city index, missing plots zero.
    std::int32_t current_era = 0;
    std::int32_t powered_row_bonus = 0;
    std::int32_t extra_per_population_q8 = 0;
    std::int32_t other_base_q8 = 0;  // Districts, trade and remaining base steps.
    std::int32_t modifier_percent_q8 = 0;  // +10% is 2560.
};

struct GrowthSources {
    std::span<const GrowthBuilding> buildings{};
    HousingSources housing{};
    AmenitySources amenities{};
    FoodSources food{};
};

// Resolved for this growth step, after production and before population changes.
struct GrowthInputs {
    std::int32_t food_yield_q8;
    std::int32_t housing;
    std::int32_t amenities;
    std::int32_t loyalty_q8 = 100 * 256;
    std::int32_t city_modifier_q8 = 0;  // Additive fraction from active effects.
    std::int32_t start_era_growth_percent = 0;
    const GrowthRates* start_era_rates = nullptr; // Overrides the resolved rate.
};

enum class GrowthNotification : std::uint32_t {
    starving = 0xba4af0fb, food_focus = 0x9b27fd19,
    housing = 0x9efbc217, low_amenities = 0xffad0d16
};

// Post-population queries can observe effects of earlier notifications.
struct GrowthTurn {
    std::int32_t turn = 0;
    WorkerCityID city{};
    bool food_favored = false; // Fallback when the worker binding lacks a food row.
    std::function<void(WorkerCityID, GrowthNotification)> notify{};
    std::function<std::int32_t()> housing{}, amenities{};
};

struct CityGrowth {
    found_city::Record* parent = nullptr;
    struct FeatureAppeal { std::int32_t feature, amount; };
    std::vector<FeatureAppeal> feature_appeal{};
    GrowthSources sources{}; // Only the housing and amenity modifiers are Growth state.
    std::int32_t extra_appeal = 0;
    bool universal_fresh_water = false;
    std::int32_t food_q8 = 0;
    std::int32_t other_growth_q8 = 0;
    std::int32_t last_starving = INT32_MIN, last_food_focus = INT32_MIN;
    std::int32_t last_housing = INT32_MIN, last_low_amenities = INT32_MIN;

    // Linux XP2 RVA 0x288a180
    CityGrowth() noexcept = default;
    ~CityGrowth() noexcept;
    CityGrowth(const CityGrowth& other);
    CityGrowth& operator=(const CityGrowth& other);

    void Initialize(found_city::Record&);
    [[nodiscard]] found_city::Record& EditCity();
    void BroadcastPopulationChange() const;
    [[nodiscard]] const found_city::Record& GetCity() const;
    void DoFoundCity();
    void ChangeOtherGrowthModifier(std::int32_t delta_q8) noexcept;

    [[nodiscard]] std::int32_t GetExtraAppeal() const;
    void ChangeExtraAppeal(std::int32_t delta);
    [[nodiscard]] std::int32_t GetFeatureAppealModifier(std::int32_t feature) const;
    [[nodiscard]] std::vector<FeatureAppeal>::const_iterator FindFeatureAppealModifier(
        std::int32_t feature) const;
    [[nodiscard]] std::vector<FeatureAppeal>::iterator FindUpdateFeatureAppealModifier(
        std::int32_t feature);
    void ChangeFeatureAppealModifier(std::int32_t feature, std::int32_t delta);
    void RemoveFeatureAppealModifier(std::int32_t feature);

    [[nodiscard]] std::int32_t GetFood() const noexcept;
    [[nodiscard]] static GrowthInputs ResolveInputs(
        const City& city, const GrowthSources& sources, const CityCitizens& citizens,
        const Economic& economic);
    [[nodiscard]] static std::int32_t GetFoodSurplus(
        const City& city, std::int32_t yield_q8, const Economic& economic);
    [[nodiscard]] static bool HasAqueduct(const HousingSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromWater(const HousingSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromBuildings(const GrowthSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromImprovements(const HousingSources& sources);
    [[nodiscard]] static std::int32_t AdjustHousingForAppeal(const DistrictHousing& district) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromDistricts(const HousingSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousing(const GrowthSources& sources);
    [[nodiscard]] static std::int32_t GetAmenitiesFromLuxuries(const AmenitySources& sources);
    [[nodiscard]] static std::int32_t GetAmenitiesFromEntertainment(const GrowthSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetAmenitiesFromReligion(const AmenitySources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetAmenitiesLostFromWarWeariness(
        const AmenitySources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetAmenities(
        const GrowthSources& sources, const Economic& economic);
    [[nodiscard]] static std::int32_t GetAmenitiesNeeded(const City& city, const Economic& economic);
    [[nodiscard]] static Happiness GetHappiness(
        const City& city, std::int32_t amenities, const Economic& economic);
    [[nodiscard]] static std::int32_t GetHappinessGrowthModifier(
        const City& city, std::int32_t amenities, const Economic& economic);
    // These modifiers are Q8 fractions. An overall multiplier of 256 means full growth.
    [[nodiscard]] static std::int32_t GetHousingGrowthModifier(
        const City& city, std::int32_t housing, const Economic& economic);
    [[nodiscard]] static std::int32_t GetLoyaltyLevel(std::int32_t loyalty_q8) noexcept;
    [[nodiscard]] static std::int32_t GetLoyaltyGrowthModifier(std::int32_t loyalty_q8) noexcept;
    [[nodiscard]] static std::int32_t GetOccupationGrowthModifier(float multiplier = 0.0f) noexcept;
    [[nodiscard]] static std::int32_t GetOtherGrowthModifier(
        const GrowthInputs& inputs, std::int32_t stored_q8 = 0);
    [[nodiscard]] static std::int32_t GetOverallGrowthModifier(
        const City& city, const GrowthInputs& inputs, const Economic& economic);
    // Forecasts return -1 if the current food change cannot cause the event.
    [[nodiscard]] static std::int32_t GetTurnsUntilGrowth(
        const City& city, const GrowthInputs& inputs, const Economic& economic);
    [[nodiscard]] static std::int32_t GetTurnsUntilStarvation(
        const City& city, std::int32_t yield_q8, const Economic& economic);
    // Omit effects for the isolated food/population calculation used by the CLI.
    static void DoCityGrowth(City& city, const GrowthInputs& inputs, const Economic& economic,
        const PopulationEffects* effects = nullptr, const GrowthTurn& turn = {});
    static void AddGrowth(City& city, std::int32_t delta_q8, const Economic& economic,
        const PopulationEffects* effects = nullptr);
};

struct City {
    City(std::int32_t population, std::int32_t food_q8) noexcept
        : population(population) { growth.food_q8 = food_q8; }

    std::int32_t population;
    CityGrowth growth;

    [[nodiscard]] std::int32_t GetPopulation() const noexcept;
    void ChangePopulation(std::int32_t delta, const PopulationEffects* effects = nullptr);

    // Food-specific paths of the city yield queries. Results are signed Q8.
    [[nodiscard]] static std::int32_t GetFoodFromTiles(
        const FoodSources& food, const CityCitizens& citizens) noexcept;
    [[nodiscard]] static std::int32_t CalculateFoodFromBuildingType(
        const BuildingFood& food, bool fully_powered, std::int32_t powered_row_bonus) noexcept;
    [[nodiscard]] static std::int32_t ApplyBuildingFoodModifiers(
        std::int32_t base_q8, const BuildingFood& food) noexcept;
    [[nodiscard]] static std::int32_t CalculateFoodFromOwnedBuilding(
        const GrowthBuilding& building, const GrowthSources& sources);
    [[nodiscard]] static std::int32_t CalculateFoodFromBuildings(const GrowthSources& sources);
    [[nodiscard]] std::int32_t GetFoodFromPopulation(const FoodSources& food) const noexcept;
    [[nodiscard]] std::int32_t GetFoodYield(
        const GrowthSources& sources, const CityCitizens& citizens) const;
};

void growth_command(std::istream& input, std::ostream& output);

}  // namespace c6

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Growth
namespace GameCore::City {
class Growth {
public:
    // No separate body
    void SetOtherGrowthModifier(GameCore::FixedPoint);
    // No separate body
    void ChangeUniversalFreshWaterHousingBonus(bool);
    // XP2 declaration 0x288c220
    void RestoreVisualState();
    // XP2 declaration 0x288c230
    AutoVariableString toString() const;
private:
    GameCore::ParentPtr<GameCore::City::Instance> m_pCity;  // offset 0x0
    GameCore::City::FeatureAppealModifierArray m_aFeatureAppealModifiers;  // offset 0x8
    int m_iHousingFromWaterModifier;  // offset 0x20
    int m_iHousingFromBuildingsModifier;  // offset 0x24
    int m_iHousingFromImprovementsModifier;  // offset 0x28
    int m_iHousingFromDistrictsModifier;  // offset 0x2c
    int m_iHousingFromCivicsModifier;  // offset 0x30
    int m_iHousingFromGreatPeopleModifier;  // offset 0x34
    int m_iHousingFromStartingEraModifier;  // offset 0x38
    int m_iHousingFromGreatWorksModifier;  // offset 0x3c
    int m_iAmenitiesFromEntertainmentModifier;  // offset 0x40
    int m_iAmenitiesFromCivicsModifier;  // offset 0x44
    int m_iAmenitiesFromGreatPeopleModifier;  // offset 0x48
    int m_iAmenitiesFromCityStatesModifier;  // offset 0x4c
    int m_iAmenitiesFromReligionModifier;  // offset 0x50
    int m_iAmenitiesFromNationalParksModifier;  // offset 0x54
    int m_iAmenitiesFromStartingEraModifier;  // offset 0x58
    int m_iAmenitiesFromImprovementsModifier;  // offset 0x5c
    int m_iAmenitiesFromGovernorsModifier;  // offset 0x60
    int m_iAmenitiesFromDistrictsModifier;  // offset 0x64
    int m_iAmenitiesFromNaturalWondersModifier;  // offset 0x68
    int m_iAmenitiesFromTraitsModifier;  // offset 0x6c
    int m_iAmenitiesFromReligionFollowers;  // offset 0x70
    int m_iAmenitiesFromReligionMinimumFollowers;  // offset 0x74
    int m_iExtraAppeal;  // offset 0x78
    bool m_bUniversalFreshWaterHousingBonus;  // offset 0x7c
    GameCore::FixedPoint m_xFood;  // offset 0x80
    GameCore::FixedPoint m_xOtherGrowthModifier;  // offset 0x84
    int m_iTurnLastNotifiedStarvation;  // offset 0x88
    int m_iTurnLastNotifiedFoodFocus;  // offset 0x8c
    int m_iTurnLastNotifiedNeedHousing;  // offset 0x90
    int m_iTurnLastNotifiedNeedAmenities;  // offset 0x94
    int m_iNoFreshWaterHousing;  // offset 0x98
    int m_iAddAmenityPerAdjacentLuxury;  // offset 0x9c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Rules::Economic::Instance
namespace GameCore::Rules::Economic {
class Instance : public GameCore::Rules::Economic::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2be5c70
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2be2e10
    Instance();
    // XP2 declaration 0x2be2de0
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2be2e00
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2be5c90
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2be2e70
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2be2e30
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2be2e40
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
    // XP2 declaration 0x2be36f0
    bool IsPopulationDistrict(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2be3930
    int AdjustForGameSpeedInverted(int iStandardSpeedValue);
    static const int FAVOR_CONSTANT = 5;
    // XP2 declaration 0x2be52f0
    int GetFavorForEmergency();
    // XP2 declaration 0x2be5300
    int GetPlayerFavorForMemberSucceedEmergency(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2be5350
    int GetPlayerFavorForTargetSucceedEmergency(GameCore::PlayerTypes ePlayer);
protected:
    uint m_uiLastReadVersion;  // offset 0x8
};
}
#endif // XP2 scaffold
