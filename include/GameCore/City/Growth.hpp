#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Map/IInstance.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace GameCore::Definition {
class Project_GreatPersonPoint;
class ProjectPrereq;
class Project_YieldConversion;
}

namespace Simulation {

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
}

namespace GameCore::City { struct BuildQueue; struct Buildings; }
namespace GameCore::Configuration::Game { struct Instance; }
namespace GameCore::Definition { struct StartEra; }

namespace GameCore::Player {

class Resources;

class Treasury;

} // namespace GameCore::Player

namespace GameCore::Map::Plot { struct CityAttributes; }
namespace GameCore::City { struct Instance; }
namespace GameCore::Rules::Appeal { struct Instance; }
namespace Simulation::PlotYield { struct CityState; struct Plot; }
namespace GameCore::Definition { struct Resource; }
namespace GameCore::Map::Improvement { struct Yields; }
namespace GameCore::City { struct Religion; }
namespace GameCore::Game { struct Religion; }

namespace Simulation {

struct GrowthRates {
    const GameCore::Configuration::Game::Instance& configuration;
    std::span<const std::int32_t> rates; // GrowthRate in StartEras collection order.

    [[nodiscard]] const std::int32_t* FindStartEra(std::uint32_t key) const;
    [[nodiscard]] std::int32_t GetGrowthRate() const;
    [[nodiscard]] const GameCore::Definition::StartEra* At(std::uint32_t index) const noexcept;
    [[nodiscard]] std::uint32_t size() const noexcept;
    [[nodiscard]] std::uint32_t GetCount() const noexcept;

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

}

namespace GameCore::Definition {

struct Building_XP2 {
    std::int32_t housing = 0;
    std::int32_t entertainment = 0;
    bool present = false;
    bool pillaged = false;
    std::int32_t power_bonus = 0;
    std::int32_t regional_range = 0;
    std::span<const Simulation::RegionalBuilding> regional_copies{};
    Simulation::BuildingFood food{};

    // Building_XP2 definition flags are independent of local damage.
    std::uint32_t building_type_hash = 0;
    bool blocks_coastal_flooding = false, bridge = false, canal_wonder = false;
    bool nuclear_reactor = false, pillage = false, prevents_floods = false;
    std::int32_t cost_per_sea_level = 0, cost_per_tile = 0, required_power = 0;
    const Resource* resource_converted_to_power = nullptr;

    [[nodiscard]] std::int32_t GetEntertainmentBonusWithPower() const noexcept;
    [[nodiscard]] std::uint32_t GetTypeHash() const noexcept;
    [[nodiscard]] bool IsBlocksCoastalFlooding() const noexcept;
    [[nodiscard]] bool IsBridge() const noexcept;
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const noexcept;
    [[nodiscard]] bool IsCanalWonder() const noexcept;
    [[nodiscard]] std::int32_t GetCostMultiplierPerSeaLevel() const noexcept;
    [[nodiscard]] std::int32_t GetCostMultiplierPerTile() const noexcept;
    [[nodiscard]] bool IsNuclearReactor() const noexcept;
    [[nodiscard]] bool IsPillage() const noexcept;
    [[nodiscard]] bool IsPreventsFloods() const noexcept;
    [[nodiscard]] std::int32_t GetRequiredPower() const noexcept;
    [[nodiscard]] const GameCore::Definition::Resource* GetResourceTypeConvertedToPowerReference() const noexcept;

public:
    // XP2 declaration 0x20a12b0
    const GameCore::Definition::Building * GetBuildingReference() const;
    void SetBuildingType(const char * buildingType);
    void SetResourceTypeConvertedToPower(const char* value);
    // XP2 declaration 0x2227980
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetIsBlocksCoastalFlooding(bool value);
    void SetIsBridge(bool value);
    void SetIsCanalWonder(bool value);
    void SetCostMultiplierPerSeaLevel(std::int32_t value);
    void SetCostMultiplierPerTile(std::int32_t value);
    void SetEntertainmentBonusWithPower(std::int32_t value);
    void SetIsNuclearReactor(bool value);
    void SetIsPillage(bool value);
    void SetIsPreventsDrought(bool value);
    void SetIsPreventsFloods(bool value);
    void SetRequiredPower(std::int32_t value);
    // XP2 declaration 0x22796d0
    // XP2 declaration 0x2279700
    void Destruct();
    std::int32_t GetDatabaseRowId() const;
    const GameCore::Definition::Building* building_reference{};
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    void SetResourceTypeConvertedToPowerReference(const GameCore::Definition::Resource * resourceTypeConvertedToPowerReference);
    void SetCollectionIndex(std::uint32_t value);
    std::string m_BuildingType{};
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;

    std::int32_t database_row_id{};
    bool prevents_drought{};
    std::optional<std::string> resource_type_converted_to_power{};
    std::uint32_t collection_index{};
};

} // namespace GameCore::Definition

namespace Simulation {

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
    const GameCore::City::Instance& city;
    const GameCore::Map::Improvement::Yields& rules;
    std::span<const GameCore::Map::Plot::CityAttributes> plots;
    std::span<const ImprovementHousingRule> improvements{}; // By improvement type.

    [[nodiscard]] const GameCore::City::Instance& GetCity() const noexcept;
    [[nodiscard]] static WorkerCityID GetWorkingCity(const GameCore::Map::Plot::CityAttributes& plot) noexcept;
    [[nodiscard]] const PlotYield::CityState* GetWorkingCity(PlotCoord location) const;
    [[nodiscard]] static std::int32_t GetResourceType(const PlotYield::Plot& plot) noexcept;
    [[nodiscard]] static std::uint32_t GetResourceClassTypeHash(const GameCore::Definition::Resource& row) noexcept;
    [[nodiscard]] const GameCore::Definition::Resource* FindResource(std::uint32_t key) const noexcept;
    [[nodiscard]] std::int32_t CountLocalResourceTypes(std::int32_t type, bool improved) const;
    [[nodiscard]] const GameCore::Definition::Resource* At(std::uint32_t index) const noexcept;
    [[nodiscard]] std::int32_t FindIndex(std::uint32_t key) const noexcept;
    [[nodiscard]] std::uint32_t size() const noexcept;
    [[nodiscard]] std::uint32_t GetCount() const noexcept;

};

struct AdjacentLuxuryVisitor {
    std::int32_t& count;
    const GrowthPlots& area;
    void operator()(const GameCore::Map::IInstance::Plot* plot) const;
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

struct ProjectConversion {
    std::int32_t yield, percent;
};

struct ProjectRequirement {
    std::int32_t project, minimum;
};

}

namespace GameCore::Definition {

// Growth and production share the same base project definition.
struct Project {
    std::string type{};
    std::uint32_t hash = 0;
    std::int32_t cost = 0, parameter = 0;
    std::int32_t visual_building = -1, create_building = -1;
    std::span<const Simulation::ProjectConversion> conversions{};
    std::span<const std::int32_t> consumed_buildings{};
    bool outer_repair = false, unlocks_from_effect = false;
    bool xp1_unlocks_from_effect = false, xp2_unlocks_from_effect = false;
    bool hero = false;
    std::optional<std::int32_t> simultaneous_limit{}, player_limit{};
    std::span<const Simulation::ProjectRequirement> prerequisites{};
    std::int32_t technology = -1, civic = -1, required_building = -1;
    std::int32_t prerequisite_district = -1;
    std::span<const std::int32_t> replacements{};
    // A present Project_MODE row with unresolved resource uses -1.
    std::optional<std::int32_t> product_resource{};
    // Base project row, distinct from the XP2 required_building above.
    std::int32_t prerequisite_resource = -1, prerequisite_building = -1;
    bool space_race = false, present = true;

    std::optional<std::int32_t> while_active{};
    std::uint32_t collection_index = 0, cost_progression_model_hash = 0;
    std::string short_name{};
    const GameCore::Definition::Civic* prereq_civic = nullptr;
    const GameCore::Definition::District* prereq_district = nullptr;
    const GameCore::Definition::Resource* prereq_resource = nullptr;
    const GameCore::Definition::Technology* prereq_tech = nullptr;
    const GameCore::Definition::Building* required_building_reference = nullptr;
    using Points = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>;
    using Prereqs = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>;
    using Conversions = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>;
    Points great_person_points{};
    Prereqs prereq_projects{};
    Conversions yield_conversions{};

    [[nodiscard]] std::optional<std::int32_t> GetAmenitiesWhileActive() const noexcept;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const noexcept;
    [[nodiscard]] std::uint32_t GetTypeHash() const noexcept;
    [[nodiscard]] const char* GetTypeName() const noexcept;
    [[nodiscard]] std::int32_t GetCost() const noexcept;
    [[nodiscard]] std::uint32_t GetCostProgressionModelHash() const noexcept;
    [[nodiscard]] std::int32_t GetCostProgressionParam1() const noexcept;
    [[nodiscard]] std::optional<std::int32_t> GetMaxPlayerInstances() const noexcept;
    [[nodiscard]] bool IsOuterDefenseRepair() const noexcept;
    [[nodiscard]] const char* GetProjectType() const noexcept;
    [[nodiscard]] std::uint32_t GetProjectTypeHash() const noexcept;
    [[nodiscard]] const char* GetShortName() const noexcept;
    [[nodiscard]] bool IsSpaceRace() const noexcept;
    [[nodiscard]] bool IsUnlocksFromEffect() const noexcept;
    [[nodiscard]] const Points& GetGreatPersonPointsReference() const noexcept;
    [[nodiscard]] const GameCore::Definition::Civic* GetPrereqCivicReference() const noexcept;
    [[nodiscard]] const GameCore::Definition::District* GetPrereqDistrictReference() const noexcept;
    [[nodiscard]] const Prereqs& GetPrereqProjectCollectionReference() const noexcept;
    [[nodiscard]] const GameCore::Definition::Resource* GetPrereqResourceReference() const noexcept;
    [[nodiscard]] const GameCore::Definition::Technology* GetPrereqTechReference() const noexcept;
    [[nodiscard]] const GameCore::Definition::Building* GetRequiredBuildingReference() const noexcept;
    [[nodiscard]] const Conversions& GetYieldConversionsCollectionReference() const noexcept;

public:
    bool IsWMD() const;
    std::int32_t GetDatabaseRowId() const;
    const GameCore::Definition::ProjectPrereqReferenceCollection & GetAntecedantProjectCollectionReference() const;
    void SetAdvisorType(const char* value);
    void SetCostProgressionModel(const char* value);
    void SetDescription(const char* value);
    void SetName(const char* value);
    void SetPopupText(const char* value);
    void SetPrereqCivic(const char* value);
    void SetPrereqDistrict(const char* value);
    void SetPrereqResource(const char* value);
    void SetPrereqTech(const char* value);
    void SetProjectType(const char* value);
    void SetRequiredBuilding(const char* value);
    void SetShortName(const char* value);
    void SetVisualBuildingType(const char* value);
    // XP2 declaration 0x2241fc0
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetAmenitiesWhileActive(const std::optional<int>& value);
    void SetCost(std::int32_t value);
    void SetCostProgressionParam1(std::int32_t value);
    void SetMaxPlayerInstances(const std::optional<int>& value);
    void SetIsOuterDefenseRepair(bool value);
    void SetIsSpaceRace(bool value);
    void SetIsUnlocksFromEffect(bool value);
    void SetIsWMD(bool value);
    // XP2 declaration 0x227eac0
    // XP2 declaration 0x227eba0
    void Destruct();
    GameCore::Definition::ProjectPrereqReferenceCollection antecedant_project_collection_reference{};
    void SetAntecedantProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference);
    void SetGreatPersonPointsReference(GameCore::Definition::Project_GreatPersonPointReferenceCollection && greatPersonPointsReference);
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    void SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference);
    void SetPrereqProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && prereqProjectCollectionReference);
    void SetPrereqResourceReference(const GameCore::Definition::Resource * prereqResourceReference);
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    void SetRequiredBuildingReference(const GameCore::Definition::Building * requiredBuildingReference);
    void SetVisualBuildingReference(const GameCore::Definition::Building * visualBuildingReference);
    void SetYieldConversionsCollectionReference(GameCore::Definition::Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference);
    void SetCollectionIndex(std::uint32_t value);
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char* GetName() const;
    // XP2 declaration 0x285f7a0
    const GameCore::Definition::Building * GetVisualBuildingReference() const;

    std::int32_t database_row_id{};
    std::optional<std::string> advisor_type{};
    std::string cost_progression_model{};
    std::optional<std::string> description{};
    std::string name{};
    std::optional<std::string> popup_text{};
    std::optional<std::string> prereq_civic_name{};
    std::optional<std::string> prereq_district_name{};
    std::optional<std::string> prereq_resource_name{};
    std::optional<std::string> prereq_tech_name{};
    std::optional<std::string> required_building_name{};
    std::optional<std::string> visual_building_type{};
    bool wmd{};
};

} // namespace GameCore::Definition

namespace Simulation {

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
    const GameCore::City::BuildQueue* queue = nullptr;
    std::span<const GameCore::Definition::Project> projects{}; // By project index.
    std::span<const std::int32_t> followers{};  // Per religion.
    std::int32_t war_weariness = 0;
    std::int32_t bankruptcy = 0;

    // Optional live bindings replace the corresponding resolved numbers.
    const GameCore::City::Buildings* buildings = nullptr;
    const GrowthPlots* area = nullptr;
    std::uint32_t city_id = UINT32_MAX; // Owner's resources and diplomacy use the full ID.
    const GameCore::Player::Resources* resources = nullptr;
    const CityWarWeariness* diplomacy = nullptr;
    const GameCore::Player::Treasury* treasury = nullptr;
    const GameCore::City::Religion* faith = nullptr;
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
    // The owner supplies food surplus. Yield reads use the live plot rules directly.
    std::function<std::int32_t()> food_surplus_q8{};
    const GameCore::Map::Improvement::Yields* yield_rules = nullptr;
    std::function<void(WorkerCityID, PlotCoord, std::int32_t count, std::int32_t)> report_workers{};
    std::function<void(PlotCoord, ImprovementWork)> report_improvement{};
    GameCore::Rules::Appeal::Instance* appeal = nullptr;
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

}

namespace GameCore::City {

struct Citizens {
    std::vector<Simulation::PlotWorkers> plots{};  // City index order, center first.
    std::int32_t unassigned = 0;
    std::int32_t assigned = 0;
    std::vector<Simulation::WorkerYield> focus{};
    bool pending_post_load = false;
    const Instance* parent = nullptr;

    // The in-place constructor keeps short, aggregate worker fixtures usable.
    void Construct(std::size_t yield_count);
    void Initialize(const Instance*, std::size_t yield_count);
    void Initialize(const Instance& city, std::size_t yield_count) {
        Initialize(&city, yield_count);
    }
    // The paired focus and plot vectors are destroyed in reverse declaration
    // order. The borrowed city has no teardown.
    // Linux XP2 RVA 0x286eb20
    ~Citizens() = default;
    Citizens& operator=(const Citizens&);
    void ResetVariable(std::size_t yield_count);
    void InitializePostLoad(GameCore::Rules::Appeal::Instance*);
    [[nodiscard]] const Instance& GetCity() const;
    [[nodiscard]] std::int32_t GetNumUnassignedCitizens() const noexcept;

    [[nodiscard]] bool IsPlotWorked(const GameCore::Map::IInstance&, const Simulation::PlotCoord&) const;
    [[nodiscard]] std::int32_t GetPlotWorkers(const GameCore::Map::IInstance&, const Simulation::PlotCoord&) const;
    [[nodiscard]] bool IsPlotWorked(const GameCore::Map::IInstance&, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] std::int32_t GetPlotWorkers(const GameCore::Map::IInstance&, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] bool IsPlotForceWorked(const GameCore::Map::IInstance&, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] std::int32_t GetPlotForcedWorkers(const GameCore::Map::IInstance&, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] std::int32_t GetPlotIndexWorkers(std::int32_t index) const noexcept;
    [[nodiscard]] std::int32_t GetPlotForcedWorkers(std::int32_t index) const noexcept;
    [[nodiscard]] static std::int32_t GetPlotWorkerCapacity(
        std::int32_t index, const Simulation::WorkerInputs& inputs);
    [[nodiscard]] static bool CanWork(std::int32_t index, const Simulation::WorkerInputs& inputs);
    void SendPlotIndexWorkerChange(std::int32_t index, std::int32_t before,
        const Simulation::WorkerInputs& inputs) const;
    // Supply the selected index and capacity. A non-null notify enables reports.
    void AssignCitizenToWorkPlot(std::int32_t index, std::int32_t capacity,
        bool use_unassigned = true, const Simulation::WorkerInputs* notify = nullptr);
    void RemoveAllCitizenWorkers(const Simulation::City& city, bool notify, const Simulation::WorkerInputs& inputs);
    bool TryAssignAllWorkers(bool notify, const Simulation::WorkerInputs& inputs);
    void ForceWorkerToPlot(std::int32_t index, const Simulation::City& city, const Simulation::WorkerInputs& inputs);
    void ReallocateCitizens(const Simulation::City& city, const Simulation::WorkerInputs& inputs);
    void AssignCitizens(const Simulation::City& city, const Simulation::WorkerInputs& inputs);
    void DoFoundCity(const Simulation::City& city, const Simulation::WorkerInputs& inputs);
    void ChangeNumCitizens(const Simulation::City& city, std::int32_t delta, const Simulation::WorkerInputs& inputs);

public:
    // XP2 declaration 0x286fd20
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace Simulation {

// No borrowed state is retained by City. The caller binds its citizen component
// and the external religion, signal and reporting subscribers for this step.
struct PopulationEffects {
    GameCore::City::Citizens& citizens;
    WorkerInputs workers{};
    GameCore::City::Religion* faith = nullptr;
    const GameCore::Game::Religion* religions = nullptr;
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
    std::span<const GameCore::Definition::Building_XP2> buildings{};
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

}

namespace GameCore::City {

struct Growth {
    Instance* parent = nullptr;
    struct FeatureAppeal { std::int32_t feature, amount; };
    std::vector<FeatureAppeal> feature_appeal{};
    Simulation::GrowthSources sources{}; // Only the housing and amenity modifiers are Growth state.
    std::int32_t extra_appeal = 0;
    bool universal_fresh_water = false;
    std::int32_t food_q8 = 0;
    std::int32_t other_growth_q8 = 0;
    std::int32_t last_starving = INT32_MIN, last_food_focus = INT32_MIN;
    std::int32_t last_housing = INT32_MIN, last_low_amenities = INT32_MIN;

    // Linux XP2 RVA 0x288a180
    Growth() noexcept = default;
    ~Growth() noexcept;
    Growth(const Growth& other);
    Growth& operator=(const Growth& other);

    void Initialize(Instance&);
    [[nodiscard]] Instance& EditCity();
    void BroadcastPopulationChange() const;
    [[nodiscard]] const Instance& GetCity() const;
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
    [[nodiscard]] static Simulation::GrowthInputs ResolveInputs(
        const Simulation::City& city, const Simulation::GrowthSources& sources, const Citizens& citizens,
        const Simulation::Economic& economic);
    [[nodiscard]] static std::int32_t GetFoodSurplus(
        const Simulation::City& city, std::int32_t yield_q8, const Simulation::Economic& economic);
    [[nodiscard]] static bool HasAqueduct(const Simulation::HousingSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromWater(const Simulation::HousingSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromBuildings(const Simulation::GrowthSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromImprovements(const Simulation::HousingSources& sources);
    [[nodiscard]] static std::int32_t AdjustHousingForAppeal(const Simulation::DistrictHousing& district) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromDistricts(const Simulation::HousingSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousing(const Simulation::GrowthSources& sources);
    [[nodiscard]] static std::int32_t GetAmenitiesFromLuxuries(const Simulation::AmenitySources& sources);
    [[nodiscard]] static std::int32_t GetAmenitiesFromEntertainment(const Simulation::GrowthSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetAmenitiesFromReligion(const Simulation::AmenitySources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetAmenitiesLostFromWarWeariness(
        const Simulation::AmenitySources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetAmenities(
        const Simulation::GrowthSources& sources, const Simulation::Economic& economic);
    [[nodiscard]] static std::int32_t GetAmenitiesNeeded(const Simulation::City& city, const Simulation::Economic& economic);
    [[nodiscard]] static Simulation::Happiness GetHappiness(
        const Simulation::City& city, std::int32_t amenities, const Simulation::Economic& economic);
    [[nodiscard]] static std::int32_t GetHappinessGrowthModifier(
        const Simulation::City& city, std::int32_t amenities, const Simulation::Economic& economic);
    // These modifiers are Q8 fractions. An overall multiplier of 256 means full growth.
    [[nodiscard]] static std::int32_t GetHousingGrowthModifier(
        const Simulation::City& city, std::int32_t housing, const Simulation::Economic& economic);
    [[nodiscard]] static std::int32_t GetLoyaltyLevel(std::int32_t loyalty_q8) noexcept;
    [[nodiscard]] static std::int32_t GetLoyaltyGrowthModifier(std::int32_t loyalty_q8) noexcept;
    [[nodiscard]] static std::int32_t GetOccupationGrowthModifier(float multiplier = 0.0f) noexcept;
    [[nodiscard]] static std::int32_t GetOtherGrowthModifier(
        const Simulation::GrowthInputs& inputs, std::int32_t stored_q8 = 0);
    [[nodiscard]] static std::int32_t GetOverallGrowthModifier(
        const Simulation::City& city, const Simulation::GrowthInputs& inputs, const Simulation::Economic& economic);
    // Forecasts return -1 if the current food change cannot cause the event.
    [[nodiscard]] static std::int32_t GetTurnsUntilGrowth(
        const Simulation::City& city, const Simulation::GrowthInputs& inputs, const Simulation::Economic& economic);
    [[nodiscard]] static std::int32_t GetTurnsUntilStarvation(
        const Simulation::City& city, std::int32_t yield_q8, const Simulation::Economic& economic);
    // Omit effects for the isolated food/population calculation used by the CLI.
    static void DoCityGrowth(Simulation::City& city, const Simulation::GrowthInputs& inputs, const Simulation::Economic& economic,
        const Simulation::PopulationEffects* effects = nullptr, const Simulation::GrowthTurn& turn = {});
    static void AddGrowth(Simulation::City& city, std::int32_t delta_q8, const Simulation::Economic& economic,
        const Simulation::PopulationEffects* effects = nullptr);

public:
    // XP2 declaration 0x288c220
    void RestoreVisualState();
    // XP2 declaration 0x288c230
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace Simulation {

struct City {
    City(std::int32_t population, std::int32_t food_q8) noexcept
        : population(population) { growth.food_q8 = food_q8; }

    std::int32_t population;
    GameCore::City::Growth growth;
    // Flat production changes belong to the city before a yield view is bound.
    std::int32_t m_iProductionUnitChanges = 0;
    std::int32_t m_iProductionBuildingChanges = 0;
    std::int32_t m_iProductionDistrictChanges = 0;

    [[nodiscard]] std::int32_t GetPopulation() const noexcept;
    void ChangePopulation(std::int32_t delta, const PopulationEffects* effects = nullptr);

    // Food-specific paths of the city yield queries. Results are signed Q8.
    [[nodiscard]] static std::int32_t GetFoodFromTiles(
        const FoodSources& food, const GameCore::City::Citizens& citizens) noexcept;
    [[nodiscard]] static std::int32_t CalculateFoodFromBuildingType(
        const BuildingFood& food, bool fully_powered, std::int32_t powered_row_bonus) noexcept;
    [[nodiscard]] static std::int32_t ApplyBuildingFoodModifiers(
        std::int32_t base_q8, const BuildingFood& food) noexcept;
    [[nodiscard]] static std::int32_t CalculateFoodFromOwnedBuilding(
        const GameCore::Definition::Building_XP2& building, const GrowthSources& sources);
    [[nodiscard]] static std::int32_t CalculateFoodFromBuildings(const GrowthSources& sources);
    [[nodiscard]] std::int32_t GetFoodFromPopulation(const FoodSources& food) const noexcept;
    [[nodiscard]] std::int32_t GetFoodYield(
        const GrowthSources& sources, const GameCore::City::Citizens& citizens) const;
};

void growth_command(std::istream& input, std::ostream& output);

}  // namespace Simulation
