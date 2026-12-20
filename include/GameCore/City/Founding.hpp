#pragma once
#include "Simulation/Religion/City.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/City/Instance/BuildingYields.hpp"

#include "FAutoArchive.hpp"
#include "GameCore/City/Turn.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Map/Plot/ICityAttributes.hpp"
#include "GameCore/Player/Cities.hpp"
#include "Simulation/PlayerRoster.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "Simulation/Initialization/Types.hpp"
#include "GameCore/City/Trade.hpp"

#include <deque>
#include <new>
#include <set>
#include <string>
#include <vector>

namespace Simulation { struct PlayerBuildingProduction; struct BuildingStats; }
namespace Simulation::Initialization { struct Initializer; struct StartingGrants; struct UnitType; }
namespace GameCore::Reporting::Notification { struct PromoteUnit; }
namespace GameEffects::Objects { struct ModifierObject; }
namespace Simulation::CityTransfer { struct World; }
namespace GameCore::Map::Terrain { struct Builder; }
namespace GameCore::Rules::Appeal { struct Instance; }

namespace Simulation::FoundCity {

using Initialization::Hash;
using Initialization::Id;

using CityAttributes1 = GameCore::Map::Plot::Reflection::CityAttributes1;

}

namespace GameCore::Map::Plot {

struct CityAttributes : ICityAttributes {
    const GameCore::City::Instance* GetCity(const Simulation::TeleportOperations::World&, GameCore::Player::CityID) const override;
    const Simulation::CaptureDistrict* GetDistrict(const Simulation::TeleportOperations::World&, GameCore::Player::DistrictID) const override;
    void Initialize();
    Simulation::FoundCity::Id owner = -1, landmass = -1, continent = -1;
    bool water = false, impassable = false, city = false;
    Simulation::FoundCity::Id feature = -1, district = -1, improvement = -1, improvement_owner = -1;
    std::optional<Simulation::WorkerCityID> purchased{}, working{};
    Simulation::FoundCity::Id terrain = -1;
    std::int16_t valid_domains = 0;
    Simulation::FoundCity::Hash yield_effect = 0;
    std::uint16_t attributes = 0;
    Simulation::FoundCity::Hash district_id = UINT32_MAX; // Component ID, separate from the resolved district type.
    void Initialize(Simulation::PlotYield::Plot& live);
    void Update(const Simulation::FoundCity::CityAttributes1&, Simulation::PlotYield::Plot& live);
    [[nodiscard]] bool IsValid() const;
    [[nodiscard]] Simulation::FoundCity::Id GetPlayer() const;
    void SetPlayer(Simulation::FoundCity::Id player);
    void SetOwningCity(Simulation::FoundCity::Hash city);
    void SetWorkingCity(Simulation::FoundCity::Hash city);
    void SetWorkingCity(Simulation::WorkerCityID key);
    void SetDistrict(Simulation::FoundCity::Hash id);
    [[nodiscard]] GameCore::Player::ComponentID GetDistrict() const;
    [[nodiscard]] bool AreAllDomainsValid(Simulation::FoundCity::Id mask) const;
    void SetDomainTypeValid(Simulation::FoundCity::Id domain, bool enabled);
    void InitializeCityAttributes();
    [[nodiscard]] bool HasCityAttributes() const;
    void SetOwningCity(Simulation::WorkerCityID);
    [[nodiscard]] Simulation::FoundCity::Hash GetPlotYieldEffect() const;
    void SetPlotYieldEffect(Simulation::FoundCity::Hash);
    [[nodiscard]] Simulation::FoundCity::Id GetImprovementOwner() const;
    void SetDomainValid(Simulation::FoundCity::Id mask, bool enabled);
    void SetWorkingCity(Simulation::FoundCity::Id owner, Simulation::FoundCity::Hash city);

public:
    // XP2 declaration 0x2426880
    CityAttributes(const CityAttributes&);
    // XP2 declaration 0x27bbae0
    CityAttributes(CityAttributes&&) noexcept;
    // XP2 declaration 0x27bbbf0
    CityAttributes();
    CityAttributes& operator=(const CityAttributes&) = default;
    CityAttributes& operator=(CityAttributes&&) = default;
};

} // namespace GameCore::Map::Plot

namespace GameCore::City { struct Placement; }
namespace GameEffects::Objects { struct PlotYields; }
namespace GameEffects { struct PlotYields; }

namespace Simulation::FoundCity {

struct PlotYieldEffect {
    Hash id;
    Id plot;
    WorkerCityID city;
    Id improvement;
    std::shared_ptr<GameEffects::Objects::PlotYields> object;
};

struct Feature {
    bool settlement = true, removable = false;
};

struct StartingBuilding {
    Id building, district;
    std::optional<Id> difficulty{};
    bool minor_only = false;
};

struct Era {
    Id capital_population = 1, other_population = 1;
    Id capital_housing = 0, other_housing = 0;
    Id capital_amenities = 0, other_amenities = 0, tiles = 0;
    std::vector<StartingBuilding> buildings{};
};

struct Parameters {
    Id original_owner = -1;
    bool capital = false, original_capital = false;
    Hash transfer = Initialization::none;
    Id founded = -1;
    std::string name{};
};

}

namespace GameCore::City {

// The city owns these views even when a host has not attached the production
// roster or the map rules. Rebinding either is visible to existing readers.
struct Instance;

struct EventManager {
    Instance* parent = nullptr;
    // XP2 declaration 0x28870a0
    EventManager();
    EventManager(const EventManager&) = delete;
    EventManager& operator=(const EventManager&) = delete;
    ~EventManager();
    void Initialize(Instance&, GameCore::Game::Signals&);
    void Uninitialize();
    void OnResourceTraded(Simulation::FoundCity::Id, const Simulation::WorkerCityID&, const Simulation::WorkerCityID&);

private:
    std::function<void()> disconnect{};
};

} // namespace GameCore::City

namespace Simulation::FoundCity {

struct CityDistricts {
    CityDistricts(GameCore::City::Districts* const&, const std::vector<const PlotYield::DistrictState*>&);
    CityDistricts& operator=(CityDistricts&&);
    ~CityDistricts();
    void DestroyAll();
    GameCore::City::Districts* const& production;
    const std::vector<const PlotYield::DistrictState*>& states;
    GameCore::City::Instance* parent = nullptr;
    GameCore::City::Placement* world = nullptr;
    std::vector<Hash> ids{};
    Id extra_districts = 0;
    [[nodiscard]] Id GetExtraDistricts() const;
    void SetExtraDistricts(Id);

    void InitializeLists() const;
    void Initialize(GameCore::City::Instance&, GameCore::City::Placement&);
    [[nodiscard]] const GameCore::City::Instance& GetCity() const;
    [[nodiscard]] GameCore::City::Instance& EditCity();
    [[nodiscard]] const GameCore::Player::Instance* GetPlayer() const;
    [[nodiscard]] GameCore::Player::Instance* EditPlayer();
    [[nodiscard]] const GameCore::Player::Districts& GetOwnerDistricts() const;
    [[nodiscard]] GameCore::Player::Districts& EditOwnerDistricts();
    [[nodiscard]] const std::vector<Hash>& GetList() const;
    [[nodiscard]] std::vector<Hash>::const_iterator Begin() const;
    [[nodiscard]] std::vector<Hash>::const_iterator End() const;
    [[nodiscard]] std::vector<Hash>::const_iterator begin() const;
    [[nodiscard]] std::vector<Hash>::const_iterator end() const;
    [[nodiscard]] const DistrictWork* Find(Hash id) const;
    [[nodiscard]] const DistrictWork* GetDistrictByID(Hash id) const;
    [[nodiscard]] DistrictWork* EditDistrictByID(Hash id);
    [[nodiscard]] const DistrictWork* GetDistrictByIndex(Hash index) const;
    [[nodiscard]] DistrictWork* EditDistrictByIndex(Hash index);
    [[nodiscard]] DistrictWork* EditDistrict(Id type);
    void RemoveDistrict(Id type);
    void RemoveDistrict(DistrictWork*);
};

}

namespace GameCore::City {

struct Resources {
    Resources(const Simulation::WorkerCityID&, const std::optional<Simulation::CityYields>&, int& amenity);
    const Simulation::WorkerCityID& city;
    const std::optional<Simulation::CityYields>& rates;
    Instance* parent = nullptr;
    Simulation::FoundCity::Id harvest_bonus = 0, extra = 0, diversity_bonus = 0;
    int& extra_amenity; // Shared with the growth inputs of this component.
    std::vector<Simulation::FoundCity::Id> terrain_modifiers{}, specific_modifiers{};
    Simulation::YieldIndexList by_count{}, by_type{};
    std::optional<Simulation::GrowthPlots> area{};

    void Initialize(Instance&, std::span<const GameCore::Map::Plot::CityAttributes> plots);
    [[nodiscard]] const Instance& GetCity() const;
    [[nodiscard]] Simulation::FoundCity::Id CountLocalResources(Simulation::FoundCity::Hash resource_class) const;
    void ChangeResourceYieldByCount(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id delta);
    void ChangeYieldByNumberOfResources(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id delta);
    [[nodiscard]] Simulation::FoundCity::Id GetResourceYieldByCount(Simulation::FoundCity::Id yield) const;
    [[nodiscard]] Simulation::FoundCity::Id GetYieldByNumberOfResources(Simulation::FoundCity::Id yield) const;
    [[nodiscard]] Simulation::FoundCity::Id GetHarvestBonusModifier() const;
    void ChangeHarvestBonusModifier(Simulation::FoundCity::Id delta);
    void ChangeExtraAmenityModifier(int delta);
    void ChangeExtraAccumulationModifier(Simulation::FoundCity::Id delta);
    void ChangeExtraAccumulationForStrategicDiversityModifier(Simulation::FoundCity::Id delta);
    void ChangeExtraAccumulationSpecificResourceModifier(Simulation::FoundCity::Id resource, Simulation::FoundCity::Id delta);
    void ChangeExtraAccumulationTerrainModifier(Simulation::FoundCity::Id terrain, Simulation::FoundCity::Id delta);

public:
    // XP2 declaration 0x28b2d10
    Resources& operator=(const Resources&);
    // XP2 declaration 0x28c6740
    ~Resources();
    // DWARF: void GetLocalResourceTypes(Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & resourceCounts, bool improved) const;
    void GetLocalResourceTypes(std::vector<int> & resourceCounts, bool improved) const;
    // XP2 declaration 0x28c6d10
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace Simulation::FoundCity {

[[nodiscard]] bool IsGameStateLocked(const Initialization::Initializer&);

// Addresses must remain stable. The city turn, identity and religion components
// borrow their owning city's population and the live player's religion.
struct LoadedCity;

// Local bindings for the global services and definition tables used by XP2.
struct CityConstruction {
    GameCore::City::Placement* world = nullptr;
    GameCore::Map::Improvement::Yields* rules = nullptr;
    ProductionCatalogSizes production{};
    std::span<const UnitBuildingPrerequisite> prerequisites{};
    std::size_t yield_count = 6;
    Id loyalty = 100;
};

// The simulator stores location and original owner in the live identity view
// and the delayed death flag in the queue effects shared by admission checks.
struct IInstance {
    WorkerCityID key;
    City city{0, 0};
    GameCore::City::CulturalIdentity identity;
    PlotYield::PropertyMap properties{}, attributes{}, attribute_arrays{};
    IInstance();
    IInstance(const IInstance&) = delete;
    IInstance& operator=(const IInstance&) = delete;
};

struct CInstance : IInstance {
    GameCore::City::BuildQueue queue{};
    CInstance();
};

// Cultural identity has a separate archive between the last two city fields.
// Its C++ owner lives in the base view, so unwind this boundary explicitly.
struct CityArchive : FAutoArchive {
    FAutoArchive& identity;
    CityArchive(GameCore::City::Instance&, ArchiveSync*);
    ~CityArchive();
    void ReleasePowerAndIdentity() noexcept;

    // Later logical fields must unwind before the preceding typed auto variable.
    struct Tail {
        CityArchive& archive;
        std::size_t first = archive.variables.size();
        ~Tail();
    };
};

}

namespace GameCore::City {

struct Instance : Simulation::FoundCity::CInstance {
    std::shared_ptr<Simulation::FoundCity::LoadedCity> loaded{}; // Owns production and tourism bindings for a loaded city.
    Buildings buildings = Buildings::Construct();
    Citizens citizens{};
    Simulation::CityTurnState turn{city, queue, citizens};
    TurnManager turn_manager{};
    EventManager events{};
    Simulation::GrowthSources& growth = city.growth.sources;
    Simulation::Religion::CityView view;
    Religion faith{};
    GameCore::AI::CityBuild* m_pCityBuildAI{}; // Borrowed from CityManager.
    bool original_capital = false, center_complete = false, has_city_build_ai = true;
    Simulation::FoundCity::Id founded = -1;
    Simulation::FoundCity::Hash transfer = Simulation::Initialization::none;
    std::string name{};

    // Yield queries borrow this stable city state and the world's loaded rules.
    Simulation::PlotYield::CityState plot_state{key, -1, &buildings};
    std::optional<Simulation::CityYields> yields{};
    std::vector<Simulation::FoundCity::Id> per_unit{}, per_building{}, per_wonder{}, per_terrain_class{};
    std::vector<Simulation::FoundCity::Id> population_unit_created{};
    Simulation::FoundCity::Id max_unit_level = 2, unit_experience_q8 = 0, great_person_bonus_percent = 0;
    bool settler_consume_pop = true;
    Simulation::FoundCity::Id espionage_defense = 0, prevent_bypass = 0, prevent_melee = 0;
    Simulation::FoundCity::Id last_barbarian_invasion = -1, wonder_envoys = 0;
    Simulation::FoundCity::Hash city_build_ai_id = Simulation::Initialization::none;
    std::array<Simulation::FoundCity::Id, 64> last_warmonger_penalty{};

    Simulation::FoundCity::CityDistricts districts{queue.effects.districts, plot_state.districts};
    Resources resources{key, yields, growth.amenities.extra_per_local_luxury};
    Gold gold = Gold::Construct();
    Simulation::FoundCity::Hash controller_id = Simulation::Initialization::none;
    mutable std::shared_ptr<GameEffects::Objects::ModifierObject> modifier{};
    std::array<std::function<void()>, 3> subscriptions{};
    std::function<void(Simulation::FoundCity::Hash, GameCore::Player::ComponentID, Simulation::FoundCity::Id)> yield_report{};
    std::function<void(Simulation::FoundCity::Hash, GameCore::Player::ComponentID, Simulation::FoundCity::Id)> population_report{};
    Simulation::CityYieldEffects fallback{};
    Simulation::FoundCity::Id per_unit_fallback = 0, per_building_fallback = 0, per_wonder_fallback = 0, per_terrain_class_fallback = 0;

    // Close the archive before its borrowed values leave scope, including on
    // failed construction. The transfer manager owns the three transfer fields.
    Simulation::FoundCity::CityArchive archive;
    std::uint64_t& archive_id = archive.getHeader().m_id;
    FAutoVariable<Trade, Instance> m_kTrade;
    Simulation::FoundCity::CityArchive::Tail archive_tail{archive};
private:
    FAutoArchive& RegisterThroughResources(Simulation::WorkerCityID, const Simulation::FoundCity::CityConstruction&);
public:
    void MarkEdited(const void* field);
    bool ResetArchiveVariable(std::string_view name, Simulation::GoldResetScalars = {});

    Instance(Simulation::WorkerCityID, const GameCore::Player::Religion&, GameCore::Game::Signals* = nullptr);
    Instance(Simulation::WorkerCityID, const GameCore::Player::Religion&, const Simulation::FoundCity::CityConstruction&);
    virtual ~Instance();
    static void operator delete(Instance*, std::destroying_delete_t) noexcept;
    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;
    void Initialize(const Simulation::FoundCity::Parameters&);
    // Assign while constructing or loading a record, before roster insertion.
    void SetComponentID(Simulation::FoundCity::Id owner, Simulation::FoundCity::Hash id);
    [[nodiscard]] GameCore::Player::ComponentID GetComponentID() const;
    [[nodiscard]] Simulation::FoundCity::Id GetOwner() const;
    [[nodiscard]] Simulation::FoundCity::Hash GetID() const;
    [[nodiscard]] const Simulation::PlotCoord& GetLocation() const;
    [[nodiscard]] Simulation::FoundCity::Id GetLastBarbarianInvasionTurn() const;
    void SetLastBarbarianInvasionTurn(Simulation::FoundCity::Id);
    [[nodiscard]] Simulation::FoundCity::Id GetX() const;
    [[nodiscard]] Simulation::FoundCity::Id GetY() const;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* GetPlot(const GameCore::Map::IInstance&) const;
    [[nodiscard]] bool IsCapital() const;
    [[nodiscard]] bool IsCityState(const Simulation::Initialization::Initializer&) const;
    [[nodiscard]] bool IsHuman(const Simulation::Initialization::Initializer&) const;
    [[nodiscard]] bool IsAI(const Simulation::Initialization::Initializer&) const;
    [[nodiscard]] bool IsStateLocked(const Simulation::Initialization::Initializer&) const;
    [[nodiscard]] const BuildQueue& GetBuildQueue() const;
    [[nodiscard]] BuildQueue& EditBuildQueue();
    void AddDynamicAdjacencyBonus(DistrictTypes district, TerrainTypes terrain, FeatureTypes feature,
        bool river, int appeal, bool adjacentDistrict, YieldTypes yield, int tilesRequired,
        int amount, LocalizationString description);
    void RemoveDynamicAdjacencyBonus(DistrictTypes district, TerrainTypes terrain, FeatureTypes feature,
        bool river, int appeal, bool adjacentDistrict, YieldTypes yield);
    void AddImprovementAdjacencyBonus(DistrictTypes district, ImprovementTypes improvement, YieldTypes yield,
        int tilesRequired, int amount, LocalizationString description);
    void RemoveImprovementAdjacencyBonus(DistrictTypes district, ImprovementTypes improvement, YieldTypes yield);
    void AddYieldPerTerrainType(TerrainTypes terrain, YieldTypes yield, FixedPoint amount);
    void RemoveYieldPerTerrainType(TerrainTypes terrain, YieldTypes yield, FixedPoint amount);
    void AddCityAllowedImprovement(ImprovementTypes);
    void RemoveCityAllowedImprovement(ImprovementTypes);
    [[nodiscard]] bool GetCityAllowedImprovement(ImprovementTypes) const;
    [[nodiscard]] Simulation::FoundCity::CityDistricts& EditDistricts();
    [[nodiscard]] Simulation::DistrictWork* EditDistrict();
    [[nodiscard]] Religion& EditReligion();
    [[nodiscard]] Trade& EditTrade();
    void ChangeWonderGrantEnvoys(Simulation::FoundCity::Id delta);
    [[nodiscard]] Simulation::FoundCity::Id GetWonderGrantEnvoys() const;
    [[nodiscard]] CulturalIdentity& EditCulturalIdentity();
    [[nodiscard]] Power& EditPower();
    [[nodiscard]] const Simulation::FoundCity::CityDistricts& GetDistricts() const;
    [[nodiscard]] const Simulation::DistrictWork* GetDistrict() const;
    [[nodiscard]] const Buildings& GetBuildings() const;
    Buildings& EditBuildings();
    [[nodiscard]] const Growth& GetGrowth() const;
    [[nodiscard]] Growth& EditGrowth();
    [[nodiscard]] TurnManager& EditTurnManager();
    [[nodiscard]] bool IsDelayedDeath() const;
    [[nodiscard]] const Citizens& GetCitizens() const;
    Citizens& EditCitizens();
    [[nodiscard]] const Power& GetPower() const;
    [[nodiscard]] const CulturalIdentity& GetCulturalIdentity() const;
    [[nodiscard]] const Religion& GetReligion() const;
    [[nodiscard]] const Resources& GetResources() const;
    [[nodiscard]] Resources& EditResources();
    [[nodiscard]] const Gold& GetGold() const;
    [[nodiscard]] Gold& EditGold();
    [[nodiscard]] const Trade& GetTrade() const;
    [[nodiscard]] const Culture& GetCulture() const;
    [[nodiscard]] Culture& EditCulture();
    [[nodiscard]] const Combat& GetCombat() const;
    [[nodiscard]] Combat& EditCombat();
    [[nodiscard]] const Simulation::PlotYield::PropertyMap& GetDynamicProperties() const;
    [[nodiscard]] Simulation::PlotYield::PropertyMap& EditDynamicProperties();
    [[nodiscard]] std::shared_ptr<GameEffects::Objects::ModifierObject> GetModifierObject() const;
    void SetModifierObject(std::shared_ptr<GameEffects::Objects::ModifierObject>) const;
    void SubscribeToSignals(GameCore::Game::Signals*);
    void UnsubscribeFromSignals(bool has_game);
    void SetAiController(Simulation::FoundCity::Hash id);

    void ChangeHousingPerDistrict(Simulation::FoundCity::Id delta);
    [[nodiscard]] Simulation::FoundCity::Id GetHousingPerDistrict() const;
    void ChangeEspionageDefenseBonus(Simulation::FoundCity::Id delta);
    [[nodiscard]] Simulation::FoundCity::Id GetEspionageDefenseBonus() const;
    void SetSettlerConsumePop(bool value);
    [[nodiscard]] bool GetSettlerConsumePop() const;
    void ChangePopulationUnitCreated(Simulation::FoundCity::Id delta, Simulation::FoundCity::Id unit);
    void SetPreventBypassOuterDefenses();
    void RemovePreventBypassOuterDefenses();
    void SetPreventMeleeAttackOuterDefenses();
    void RemovePreventMeleeAttackOuterDefenses();

    void ChangeBuildingProductionBonus(Simulation::FoundCity::Id delta);
    void ChangeDistrictProductionBonus(Simulation::FoundCity::Id delta);
    void ChangeUnitProductionBonus(Simulation::FoundCity::Id delta);
    [[nodiscard]] Simulation::FoundCity::Id GetBuildingProductionBonus() const;
    [[nodiscard]] Simulation::FoundCity::Id GetDistrictProductionBonus() const;
    [[nodiscard]] Simulation::FoundCity::Id GetUnitProductionBonus() const;
    void ChangeYieldModifierFromFaithCity(GameCore::YieldTypes type, int delta);
    void ChangeYieldPerTerrainClassCities(GameCore::YieldTypes type, int delta);
    void ChangeYieldPerDistrict(GameCore::YieldTypes type, int delta);
    void ChangeYieldPerBuildingComplete(GameCore::YieldTypes, int);
    void ChangeYieldPerWonderComplete(GameCore::YieldTypes, int);
    [[nodiscard]] int GetYieldPerBuildingComplete(GameCore::YieldTypes);
    [[nodiscard]] int GetYieldPerWonderComplete(GameCore::YieldTypes);
    void ChangeYieldPerFlood(GameCore::YieldTypes type, int delta);
    [[nodiscard]] int GetYieldPerFlood(GameCore::YieldTypes type) const;
    void ChangeYieldPerUnitComplete(GameCore::YieldTypes type, int delta);
    [[nodiscard]] int GetYieldPerUnitComplete(GameCore::YieldTypes type);
    void ChangeExtraYieldPerPopulation(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id delta_q8);
    [[nodiscard]] Simulation::FoundCity::Id GetExtraYieldPerPopulation(Simulation::FoundCity::Id yield) const;
    void ChangeYieldChangesBonusWithPowerModifier(GameCore::YieldTypes type, int delta);
    [[nodiscard]] Simulation::FoundCity::Id GetYieldChangesBonusWithPowerModifier(Simulation::FoundCity::Id yield) const;
    [[nodiscard]] Simulation::FoundCity::Id GetYieldModifierFromFaithCity(Simulation::FoundCity::Id yield) const;
    void ChangeAllowIncomingRegionalStackingCount(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id delta);
    void SetYieldModifier(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id value);
    void SetFollowerYieldModifier(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id value);
    void SetYieldModifierPerGovernorTitle(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id value_q8);
    void SetYieldChange(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id value);
    Simulation::FoundCity::Id GetYieldModifier(Simulation::FoundCity::Id yield) const;
    void ChangeFollowerYieldModifier(GameCore::YieldTypes type, int delta);
    void ChangeYieldChange(GameCore::YieldTypes yield, int delta);
    void ChangeYieldModifier(GameCore::YieldTypes yield, int delta);
    void GetCityYields(std::vector<Simulation::GameAttribute>&) const;
    void GetCityBuildingYields(std::vector<Simulation::FoundCity::BuildingYieldRow>&) const;
    void GetCityBuildingPotentialYields(std::vector<Simulation::FoundCity::BuildingYieldRow>&, bool powered) const;
    void ChangeGreatPersonPointBonusPercent(int delta);
    int GetGreatPersonPointBonusPercent() const;
    void ChangeHousingFromStartingEraModifier(Simulation::FoundCity::Id delta);
    void ChangeAmenitiesFromStartingEra(Simulation::FoundCity::Id delta);

public:
    using BuildingYields = Simulation::FoundCity::BuildingYieldRow;
    const GameCore::AI::CityBuild & GetCityBuildAI() const;
    void SetCityBuildAI(GameCore::AI::CityBuild * ai);
    Simulation::FoundCity::Hash GetAiController() const;
    GameCore::AI::CityBuild & EditCityBuildAI();
    void ChangeMaxUnitLevel(int iDelta);
    bool HasCityBuildAI() const;
    // XP2 declaration 0x2894350
    bool IsKindOf(unsigned int uiType) const;
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2894b30
    const char * GetName() const;
    // XP2 declaration 0x2894b40
    const GameCore::LocalizationString & GetLocalizedName() const;
    void SetLocalizedName(const GameCore::LocalizationString & szName);
    // XP2 declaration 0x2898500
    bool RestoreVisualState();
    // XP2 declaration 0x2898630
    bool RestoreVisibility();
    void ReleaseCityBuildAI();
    void RestoreCityBuildAI();
    void PostAutoArchiveCreate();
    FAutoArchive& GetAutoArchive();
};

} // namespace GameCore::City

namespace Simulation::FoundCity {

struct CityHexspace {
    [[nodiscard]] static std::uint32_t ComputePlotsFromRadius(Id radius);
    [[nodiscard]] static std::uint32_t GetNumPlots();
    [[nodiscard]] static const GameCore::Map::IInstance::Plot* GetPlotFromCenterLocation(const GameCore::Map::IInstance&, PlotCoord, Id index);
    [[nodiscard]] static const GameCore::Map::IInstance::Plot* GetPlotFromCityIndex(const GameCore::Map::IInstance&, const GameCore::City::Instance&, Id index);
    [[nodiscard]] static const GameCore::Map::IInstance::Plot* EditPlotFromCenterLocation(GameCore::Rules::Appeal::Instance&, PlotCoord, Id index);
    [[nodiscard]] static const GameCore::Map::IInstance::Plot* EditPlotFromCityIndex(GameCore::Rules::Appeal::Instance&, const GameCore::City::Instance&, Id index);
    [[nodiscard]] static Id GetCityIndexFromPlot(PlotCoord center, PlotCoord target, Id width, Id height,
        bool wrap_x, bool wrap_y);
    [[nodiscard]] static Id GetCityIndexFromPlot(const GameCore::Map::IInstance&, const GameCore::City::Instance&, PlotCoord);
    [[nodiscard]] static Id GetCityIndexFromPlot(const GameCore::Map::IInstance&, const GameCore::City::Instance&, const GameCore::Map::IInstance::Plot&);
    [[nodiscard]] static const GameCore::Map::IInstance::Plot* FindClosestCityPlot(const GameCore::Map::Improvement::Yields&, const GameCore::City::Instance&, PlotCoord);
    [[nodiscard]] static const GameCore::Map::IInstance::Plot* EditClosestCityPlot(GameCore::Rules::Appeal::Instance&, const GameCore::City::Instance&, PlotCoord);
};

struct Player {
    Player(GameCore::Player::Instance* parent = nullptr);
    using List = PlayerRoster<GameCore::City::Instance, GameCore::Player::Cities>;
    List cities{};
    Hash peak = 0;
    [[nodiscard]] Hash Capacity() const;
    [[nodiscard]] Hash Size() const;
    [[nodiscard]] Hash FreeSize() const;
    [[nodiscard]] Hash BeginFreeEntryIndex() const;
    [[nodiscard]] Hash NextFreeEntryIndex(Hash index) const;
    [[nodiscard]] Id GetLastIndex() const;
    [[nodiscard]] const GameCore::City::Instance* GetAtIndex(Id index) const;
    [[nodiscard]] const GameCore::City::Instance* BeginIndex(Id& cursor) const;
    [[nodiscard]] const GameCore::City::Instance* NextIndex(Id& cursor) const;
    void Destroy();
    void Reserve(Hash count);
    GameCore::City::Instance* AddAt(Hash id, const GameCore::Player::Religion&, const CityConstruction& = {});
    GameCore::City::Instance* CreateAt(Hash id, const GameCore::Player::Religion&, const CityConstruction& = {});

    // Storage behind the player production manager's borrowed queue span.
    std::vector<GameCore::City::BuildQueue*> queues{};
    PlayerBuildingProduction* production = nullptr;
    void RefreshQueues();
    void AddBlock();
    GameCore::City::Instance* Add(Id owner, const GameCore::Player::Religion&, const CityConstruction& = {});
    void Remove(Hash id);
    Id home_continent = -1, extra_off_continent = 0, modified_tiles = 0;
    std::vector<Id> continents{};
    bool fresh_water_housing = false, annex_with_tokens = false;
    Id most_tokens = 0;
    std::map<Id, Id> tokens{};
    GameCore::Player::Instance* owner = nullptr;
    [[nodiscard]] const GameCore::Player::Instance& GetPlayer() const;
    [[nodiscard]] const List& GetList() const;
    [[nodiscard]] List::iterator Begin();
    [[nodiscard]] List::iterator End();
    [[nodiscard]] List::const_iterator Begin() const;
    [[nodiscard]] List::const_iterator End() const;
    [[nodiscard]] Hash GetPeakCities() const;
    [[nodiscard]] Id GetNumOriginalCapitalsCaptured() const;
    void SetCitiesFreshWaterHousingBonus(bool enabled);
    [[nodiscard]] bool HasCitiesFreshWaterHousingBonus() const;
    void SetHomeContinent(Id continent);
    void ChangeExtraStartingPopulationOffHomeContinent(Id delta);
    [[nodiscard]] Id GetExtraStartingPopulationOffHomeContinent() const;
};

enum class Step {
    feature_removed, initialized, appeal, district_complete, valid_domains,
    population, expel, activate_improvement, annexed, district_costs, city_ai,
    starting_buildings, created, new_continent, capital_changed, failed_placement,
    identity_created, delayed_death, remove_sight, formation_changed, renamed
};

}

namespace GameCore::City {

// Per-game city stores, shared map queries, definitions and subscriber hooks.
// The initializer supplies the map, player lists, turn, configuration and RNG.
struct Placement {
    Simulation::Initialization::StartingGrants& grants;
    GameCore::Game::Religion& religions;
    std::map<Simulation::FoundCity::Id, Simulation::FoundCity::Player> players{};
    std::vector<GameCore::Map::Plot::CityAttributes> plots{};
    std::map<Simulation::FoundCity::Id, Simulation::FoundCity::Id> landmass_sizes{};
    // Zero is the reserved default. Attribute data stays on the plot.
    Simulation::FoundCity::Hash next_attribute = 1;
    std::vector<std::uint16_t> free_attributes{};
    Simulation::FoundCity::Hash yield_serial = 0;
    std::shared_ptr<GameEffects::PlotYields> plot_modifiers{};
    Simulation::ArchiveSync* city_sync = nullptr;
    GameEffects::PlotYields& PlotModifiers();
    GameCore::Map::Improvement::Yields* yield_rules = nullptr;
    Simulation::PlotYield::PlotEffects preview_effects{};
    GameCore::Map::Terrain::Builder* terrain_builder = nullptr;
    GameCore::Rules::Appeal::Instance* appeal = nullptr;
    std::function<void(const Simulation::FoundCity::PlotYieldEffect&)> yield_added{}, yield_destroyed{};
    std::function<void(Simulation::FoundCity::Id player, Simulation::FoundCity::Id plot, Simulation::FoundCity::Id delta)> visibility{};
    std::function<void(Simulation::PlotCoord, Simulation::FoundCity::Id previous)> owner_report{}; // 0xf4fe1b62
    std::function<void(Simulation::PlotCoord, std::optional<Simulation::WorkerCityID> current,
        std::optional<Simulation::WorkerCityID> prior)> owner_signal{}; // Game +0x1128
    std::function<void(Simulation::FoundCity::Hash event, Simulation::WorkerCityID, Simulation::PlotCoord)> plot_report{};
    std::function<void(Simulation::WorkerCityID, Simulation::FoundCity::Id state)> revealed_report{}; // 0x1d355e83
    std::function<void(Simulation::FoundCity::Id, Instance&, const GameCore::Map::IInstance::Plot&, std::optional<Simulation::WorkerCityID>)> annex_signal{};
    std::function<void(Simulation::PlotCoord, GameCore::Rules::Placement::ExpelOptions&)> expel{};
    std::function<void(Simulation::FoundCity::Hash, const GameCore::Unit::Instance&, Simulation::PlotCoord)> notify{};
    std::map<Simulation::FoundCity::Id, Simulation::FoundCity::Feature> features{};
    std::set<Simulation::FoundCity::Id> founders{}, capturable_improvements{};
    std::set<Simulation::FoundCity::Hash> annex_with_gold{Simulation::Initialization::major}; // Civilization levels with permission.
    std::map<Simulation::FoundCity::Hash, Simulation::FoundCity::Id> starting_tiles{};
    std::map<Simulation::FoundCity::Id, Simulation::FoundCity::Era> eras{}; // StartEra entries keyed by configured era index.
    Simulation::FoundCity::Id minimum_range = 3, center_district = -1, game_era = 0;
    std::vector<bool> capital_buildings{};
    std::vector<Simulation::UnitBuildingPrerequisite> unit_building_prerequisites{};
    Simulation::BuildingStats* stats = nullptr;
    bool unserializing = false;
    const Simulation::Identity::Context* identities = nullptr;
    Simulation::CityTransfer::World* transfers = nullptr; // Bound alongside identities by RefreshViews.
    std::function<void(Simulation::FoundCity::Hash, GameCore::Player::ComponentID)> city_report{};
    std::function<Simulation::WorkerInputs(Instance&)> workers{};
    Simulation::PlotInfluenceParameters plot_influence{};
    Simulation::FoundCity::Id barbarian_camp = -1; // Resolved improvement index when no builder is bound.
    std::function<std::vector<Simulation::FoundCity::Id>(const Instance&)> buyable{};
    // Plot index in the last argument. -1 when no plot is involved.
    std::function<void(Simulation::FoundCity::Step, Instance*, GameCore::Unit::Instance*, Simulation::FoundCity::Id)> dispatch{};
    std::function<GameCore::Reporting::Notification::PromoteUnit*(Simulation::FoundCity::Id owner)> find_promotion{};
    // Report location identifies the prior city or district in the map.
    std::function<void(Simulation::FoundCity::Hash event, GameCore::Player::ComponentID, Simulation::PlotCoord)> removal_report{};

    // The host creates and initializes the owner's optional city build component.
    std::function<std::optional<Simulation::FoundCity::Hash>(Instance&, bool loading)> create_city_build_ai{};
    std::function<void(const Instance&)> check_no_city_references{};
    std::function<void(Simulation::FoundCity::Id, std::optional<Simulation::FoundCity::Hash>)> destroy_city_build_ai{};

    [[nodiscard]] Simulation::FoundCity::Id GetStartingCapitalPopulation() const;
    [[nodiscard]] Simulation::FoundCity::Id GetStartingOtherPopulation() const;
    [[nodiscard]] Simulation::FoundCity::Id GetStartingCapitalHousing() const;
    [[nodiscard]] Simulation::FoundCity::Id GetStartingOtherHousing() const;
    [[nodiscard]] Simulation::FoundCity::Id GetStartingCapitalAmenities() const;
    [[nodiscard]] Simulation::FoundCity::Id GetStartingOtherAmenities() const;
    [[nodiscard]] Simulation::FoundCity::Id GetNumTiles() const;
    [[nodiscard]] const Instance* GetOriginalCapitalCity(Simulation::FoundCity::Id owner) const;
    [[nodiscard]] Instance* EditOriginalCapitalCity(Simulation::FoundCity::Id owner);
    [[nodiscard]] Simulation::FoundCity::Id GetGameAverageCitySize() const;
    [[nodiscard]] bool CanSetOriginalCapital(Simulation::FoundCity::Id owner) const;
    [[nodiscard]] std::optional<Simulation::WorkerCityID> FindCityWithinMinimumDistanceToCity(
        const GameCore::Map::IInstance::Plot&) const;
    void EnumerateCityMinimumDistancePlots(const Instance*, const GameCore::Map::IInstance::Visitor&) const;
    [[nodiscard]] bool IsValidFoundLocation(Simulation::FoundCity::Id owner, Simulation::FoundCity::Id x, Simulation::FoundCity::Id y) const;
    [[nodiscard]] bool IsValidFoundLocation(Simulation::FoundCity::Id owner, Simulation::PlotCoord) const;
    [[nodiscard]] bool IsValidLocation(const Instance&, Simulation::FoundCity::Id x, Simulation::FoundCity::Id y) const;
    [[nodiscard]] Simulation::FoundCity::Id GetNumStartingPlots(const Instance*) const;
    [[nodiscard]] bool IsCoastalLand(const GameCore::Map::IInstance::Plot&, Simulation::FoundCity::Id minimum) const;
    [[nodiscard]] bool IsValidForDomain(const GameCore::Map::IInstance::Plot&, Simulation::FoundCity::Id domain) const;
    void SetValidDomains(const GameCore::Map::IInstance::Plot&);
    void RestoreValidDomainData();
    [[nodiscard]] const GameCore::Map::Plot::CityAttributes& GetCityAttributes(const GameCore::Map::IInstance::Plot&) const;
    [[nodiscard]] const GameCore::Map::Plot::CityAttributes& GetAttributes(const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] const GameCore::Map::Plot::CityAttributes& GetAttributes(Simulation::FoundCity::Id index) const;
    [[nodiscard]] const GameCore::Map::Plot::CityAttributes& GetAttributes(Simulation::FoundCity::Id x, Simulation::FoundCity::Id y) const;
    [[nodiscard]] const GameCore::Map::Plot::CityAttributes& GetAttributes(Simulation::PlotCoord) const;
    GameCore::Map::Plot::CityAttributes& EditAttributes(const GameCore::Map::IInstance::Plot*);
    GameCore::Map::Plot::CityAttributes& EditAttributes(Simulation::FoundCity::Id index);
    GameCore::Map::Plot::CityAttributes& EditAttributes(Simulation::FoundCity::Id x, Simulation::FoundCity::Id y);
    GameCore::Map::Plot::CityAttributes& EditAttributes(Simulation::PlotCoord);
    [[nodiscard]] static Simulation::PlotCoord GetLocation(const Instance*);
    [[nodiscard]] static Simulation::PlotCoord GetLocation(const Simulation::DistrictWork*, const GameCore::Map::IInstance&);
    [[nodiscard]] static GameCore::Player::ComponentID GetComponentID(const Instance*);
    [[nodiscard]] static GameCore::Player::ComponentID GetComponentID(const Simulation::DistrictWork*, const GameCore::Map::Improvement::Yields&);
    [[nodiscard]] static std::string_view GetName(const Instance*);
    [[nodiscard]] std::string_view GetOwnerCivilizationAdjective(const Simulation::DistrictWork*) const;
    [[nodiscard]] Simulation::FoundCity::Id GetWorkerCount(const GameCore::Map::IInstance::Plot&) const;
    [[nodiscard]] bool IsBeingWorked(const GameCore::Map::IInstance::Plot&) const;
    GameCore::Map::Plot::CityAttributes& EditCityAttributes(const GameCore::Map::IInstance::Plot&);
    void ClearCityAttributes(const GameCore::Map::IInstance::Plot&);
    void SetOwner(const GameCore::Map::IInstance::Plot&, Simulation::FoundCity::Id player, Simulation::FoundCity::Hash city);
    void BindPlotYields(GameCore::Map::Improvement::Yields&);
    GameCore::Map::Improvement::Yields* YieldRules() const;
    [[nodiscard]] std::vector<Simulation::FoundCity::Id> BuyablePlots(const Instance&);
    [[nodiscard]] const GameEffects::PlotYieldData* GetPlotYields(Simulation::FoundCity::Hash id) const;
    void ReplacePlotYields(const GameCore::Map::IInstance::Plot&, const Instance&);
    Simulation::FoundCity::Hash AddPlotYields(const GameCore::Map::IInstance::Plot&, const Instance&, Simulation::FoundCity::Id improvement);
    void RemovePlotYields(Simulation::FoundCity::Hash id);
    void SetPurchasedByCity(Simulation::PlotCoord, Simulation::FoundCity::Id owner, Simulation::FoundCity::Hash city);
    void SetWorkingCity(Simulation::PlotCoord, Simulation::FoundCity::Id owner, Simulation::FoundCity::Hash city);
    Simulation::FoundCity::Id AnnexFailure(const GameCore::Unit::Instance*, Simulation::PlotCoord) const;
    void AnnexPlot(Instance&, Simulation::PlotCoord);
    void AnnexPlot(Instance&, Simulation::FoundCity::Id index);
    [[nodiscard]] Simulation::WorkerInputs Workers(Instance&) const;
    [[nodiscard]] Simulation::BorderExpansion CultureBorders(Instance&);
    [[nodiscard]] bool HasDistrict(const Instance&) const;
    void ReportMinimumDistance(const Instance&, const GameCore::Map::IInstance::Plot&) const;
    void StartingBuildings(Instance&, Simulation::PlotCoord, Simulation::FoundCity::Id district);
    static void RecomputeAllCosts(GameCore::Player::Districts&);
    void AcquireRingPlot(Instance&, const GameCore::Map::IInstance::Plot&, Simulation::FoundCity::Id& remaining);
    void AcquirePlots(Instance&, Simulation::FoundCity::Id count, bool include_ring);
    void OnPlayerGaveInfluenceToken(Instance*, Simulation::FoundCity::Id sender, Simulation::FoundCity::Id count);
    void DoFoundCity(Instance&);
    void Initialize(Instance&, const Simulation::FoundCity::Parameters&);
    Instance* Create(Simulation::FoundCity::Id owner, const Simulation::FoundCity::Parameters&);
    struct Parameters {
        Parameters();
        explicit Parameters(const Simulation::PlotCoord&);
        Simulation::PlotCoord m_kWhere;
    };
    Instance* Create(Simulation::FoundCity::Id owner, const Simulation::FoundCity::Parameters&, Simulation::FoundCity::Id x, Simulation::FoundCity::Id y, const Parameters* placement);
    Instance* Create(Simulation::FoundCity::Id owner, const Simulation::FoundCity::Parameters&, const Parameters&, bool transfer);
    Instance* Create(Simulation::FoundCity::Id owner, const Simulation::FoundCity::Parameters&, Simulation::PlotCoord, bool transfer);
    bool Set(Instance&, Simulation::PlotCoord, bool transfer);
    bool Set(Instance&, Simulation::FoundCity::Id x, Simulation::FoundCity::Id y, bool transfer);
    void SetName(Instance&, const char*);
    void SetAsOriginalCapital(Instance&, bool);
    void SetAsCapital(Instance&, bool);
    void AddPalace(Instance&);
    void Remove(GameCore::Unit::Instance&);
    void RemoveUnit(Simulation::FoundCity::Id owner, Simulation::Movement::Id formation, Simulation::Movement::Id unit);
    void DestroyFormation(Simulation::FoundCity::Id owner, std::optional<Simulation::Movement::Id> formation);
    void DelayedDestroy(GameCore::Unit::Instance*);
    // Call only after releasing references to the unit and its formation.
    void Destroy(GameCore::Unit::Instance*);

private:
    friend struct GameCore::Unit::Operations::FoundCity;
    [[nodiscard]] const Simulation::FoundCity::Era* StartingEra() const;
    [[nodiscard]] const GameCore::Definition::StartEra* ConfiguredStartEra() const;
    [[nodiscard]] const Simulation::FoundCity::Feature* Removable(const GameCore::Map::Plot::CityAttributes&) const;
    [[nodiscard]] const GameCore::Map::IInstance& Geometry() const;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* Near(const GameCore::Map::IInstance::Plot&, Simulation::FoundCity::Id dq, Simulation::FoundCity::Id dr) const;
    void Signal(Simulation::FoundCity::Step, Instance*, GameCore::Unit::Instance* = nullptr, Simulation::FoundCity::Id plot = -1);
    Simulation::FoundCity::Hash AddPlotYields(const GameCore::Map::IInstance::Plot&, const Instance*, Simulation::FoundCity::Id improvement);
    friend struct GameEffects::PlotYields;
    void ClearFeature(const GameCore::Map::IInstance::Plot&, Instance*, GameCore::Unit::Instance*);
    void PublishYield(const Simulation::FoundCity::PlotYieldEffect&);
};

} // namespace GameCore::City

namespace GameCore::Unit::Operations {

struct FoundCity : BaseHandler {
    static std::unique_ptr<FoundCity> Create(GameCore::City::Placement& world);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::City::Placement& world);
    GameCore::City::Placement& world;
    // Optional native preview result map. Only key 0x947248c1 is written.
    std::map<Simulation::FoundCity::Hash, Simulation::FoundCity::Id>* results;
    explicit FoundCity(GameCore::City::Placement&, std::map<Simulation::FoundCity::Hash, Simulation::FoundCity::Id>* = nullptr);
    [[nodiscard]] static Simulation::FoundCity::Hash GetOperationHash();
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool visible_only) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    static Simulation::FoundCity::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static bool MakeRequest(const Simulation::UnitOperations::Registry&, Simulation::SkipTurn::Request&);
    ~FoundCity() override;
};

} // namespace GameCore::Unit::Operations
