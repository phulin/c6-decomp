#pragma once

#include "c6/city_turn.hpp"
#include "c6/city_yield.hpp"
#include "c6/identity.hpp"
#include "c6/plot_yield.hpp"
#include "c6/starting_grants.hpp"
#include "c6/trade.hpp"

#include <deque>
#include <string>

namespace c6 { struct PromoteUnit; }
namespace c6::modifiers { struct ModifierObject; }
namespace c6::city_transfer { struct World; }
namespace c6::terrain { struct Builder; }
namespace c6::climate { struct Manager; }
namespace c6::appeal { struct Instance; }

namespace c6::found_city {

using initialization::Hash;
using initialization::Id;
using initialization::StartingUnit;

struct CityAttributes1 {
    Hash working = UINT32_MAX, owning = UINT32_MAX, district = UINT32_MAX;
    std::int16_t valid_domains = 0;
    Hash yield_effect = 0;
    std::int8_t player = -1;
    std::int16_t wonder = -1;
};

struct Plot {
    Id owner = -1, landmass = -1, continent = -1;
    bool water = false, impassable = false, city = false;
    Id feature = -1, district = -1, improvement = -1, improvement_owner = -1;
    std::optional<WorkerCityID> purchased{}, working{};
    Id terrain = -1;
    std::int16_t valid_domains = 0;
    Hash yield_effect = 0;
    std::uint16_t attributes = 0;
    Hash district_id = UINT32_MAX; // Component ID, separate from the resolved district type.
    void Initialize(plot_yield::Plot& live);
    void Update(const CityAttributes1&, plot_yield::Plot& live);
    [[nodiscard]] bool IsValid() const;
    [[nodiscard]] Id GetPlayer() const;
    void SetPlayer(Id player);
    void SetOwningCity(Hash city);
    void SetWorkingCity(Hash city);
    void SetWorkingCity(WorkerCityID key);
    void SetDistrict(Hash id);
    [[nodiscard]] NotificationTarget GetDistrict() const;
    [[nodiscard]] bool AreAllDomainsValid(Id mask) const;
    void SetDomainTypeValid(Id domain, bool enabled);
    void InitializeCityAttributes();
    [[nodiscard]] bool HasCityAttributes() const;
    void SetOwningCity(WorkerCityID);
    [[nodiscard]] Hash GetPlotYieldEffect() const;
    void SetPlotYieldEffect(Hash);
    [[nodiscard]] Id GetImprovementOwner() const;
    void SetDomainValid(Id mask, bool enabled);
    void SetWorkingCity(Id owner, Hash city);
};

struct World;

struct PlotYieldObject;
struct PlotYieldBindings;

struct PlotYieldEffect {
    Hash id;
    Id plot;
    WorkerCityID city;
    Id improvement;
    std::shared_ptr<PlotYieldObject> object;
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
    Hash transfer = initialization::none;
    Id founded = -1;
    std::string name{};
};

// The city owns these views even when a host has not attached the production
// roster or the map rules. Rebinding either is visible to existing readers.
struct Record;
struct EventManager {
    Record* parent = nullptr;
    EventManager() = default;
    EventManager(const EventManager&) = delete;
    EventManager& operator=(const EventManager&) = delete;
    ~EventManager();
    void Initialize(Record&, initialization::GameSignals&);
    void Uninitialize();
    void OnResourceTraded(Id, const WorkerCityID&, const WorkerCityID&);

private:
    std::function<void()> disconnect{};

#if 0 // XP2 scaffold
// GameCore::City::EventManager
public:
    // XP2 declaration 0x28870a0
    EventManager();
#endif // XP2 scaffold
};

struct CityDistricts {
    DistrictProduction* const& production;
    const std::vector<const plot_yield::DistrictState*>& states;
    Record* parent = nullptr;
    World* world = nullptr;
    std::vector<Hash> ids{};

    void InitializeLists() const;
    void Initialize(Record&, World&);
    [[nodiscard]] const Record& GetCity() const;
    [[nodiscard]] Record& EditCity();
    [[nodiscard]] const initialization::Player* GetPlayer() const;
    [[nodiscard]] initialization::Player* EditPlayer();
    [[nodiscard]] const PlayerDistrictProduction& GetOwnerDistricts() const;
    [[nodiscard]] PlayerDistrictProduction& EditOwnerDistricts();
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

struct CityResources {
    const WorkerCityID& city;
    const std::optional<CityYields>& rates;
    const Record* parent = nullptr;
    Id harvest_bonus = 0, extra = 0, diversity_bonus = 0;
    std::vector<Id> terrain_modifiers{}, specific_modifiers{};
    YieldIndexList by_count{}, by_type{};
    std::optional<GrowthPlots> area{};

    void Initialize(Record&, std::span<const Plot> plots);
    [[nodiscard]] const Record& GetCity() const;
    [[nodiscard]] Id CountLocalResources(Hash resource_class) const;
    void ChangeResourceYieldByCount(Id yield, Id delta);
    void ChangeYieldByNumberOfResources(Id yield, Id delta);
    [[nodiscard]] Id GetResourceYieldByCount(Id yield) const;
    [[nodiscard]] Id GetYieldByNumberOfResources(Id yield) const;
    [[nodiscard]] Id GetHarvestBonusModifier() const;
    void ChangeHarvestBonusModifier(Id delta);
    void ChangeExtraAccumulationModifier(Id delta);
    void ChangeExtraAccumulationForStrategicDiversityModifier(Id delta);
    void ChangeExtraAccumulationSpecificResourceModifier(Id resource, Id delta);
    void ChangeExtraAccumulationTerrainModifier(Id terrain, Id delta);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Resources
public:
    // XP2 declaration 0x28b2d10
    GameCore::City::Resources & operator=(const GameCore::City::Resources &);
    // XP2 declaration 0x28c66b0  stock constructor
    CityResources();
    // XP2 declaration 0x28c6740
    ~CityResources();
    // No separate body
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x28c6a40
    void GetLocalResourceTypes(Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & resourceCounts, bool improved) const;
    // XP2 declaration 0x28c6d10
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct BuildingYieldRow {
    Id building;
    std::vector<Id> amounts_q8;
};

[[nodiscard]] bool IsGameStateLocked(const initialization::Initializer&);

// Addresses must remain stable. The city turn, identity and religion components
// borrow their owning city's population and the live player's religion.
struct LoadedCity;

// Local bindings for the global services and definition tables used by XP2.
struct CityConstruction {
    World* world = nullptr;
    plot_yield::Rules* rules = nullptr;
    ProductionCatalogSizes production{};
    std::span<const UnitBuildingPrerequisite> prerequisites{};
    std::size_t yield_count = 6;
    Id loyalty = 100;
};

struct Record {
    WorkerCityID key;
    City city{0, 0};
    CityBuildQueue queue{};
    std::shared_ptr<LoadedCity> loaded{}; // Owns production and tourism bindings for a loaded city.
    CityBuildings buildings{};
    CityCitizens citizens{};
    CityTurnState turn{city, queue, citizens};
    CityTurnManager turn_manager{};
    EventManager events{};
    GrowthSources& growth = city.growth.sources;
    identity::CulturalIdentity identity;
    religion::CityView view;
    religion::CityReligion faith{};
    bool original_capital = false, center_complete = false, has_city_build_ai = true;
    Id founded = -1;
    Hash transfer = initialization::none;
    std::string name{};

    // Yield queries borrow this stable city state and the world's loaded rules.
    plot_yield::CityState plot_state{key, -1, &buildings};
    std::optional<CityYields> yields{};
    std::vector<Id> per_unit{}, per_building{}, per_wonder{}, per_terrain_class{};
    std::vector<Id> population_unit_created{};
    Id max_unit_level = 2, unit_experience_q8 = 0, great_person_bonus_percent = 0;
    bool settler_consume_pop = true;
    Id espionage_defense = 0, prevent_bypass = 0, prevent_melee = 0;
    Id last_barbarian_invasion = -1, wonder_envoys = 0;
    Hash city_build_ai_id = initialization::none;
    std::array<Id, 64> last_warmonger_penalty{};

    CityDistricts districts{queue.effects.districts, plot_state.districts};
    CityResources resources{key, yields};
    CityGold gold = CityGold::Construct();
    trade::CityTrade trade{key};
    plot_yield::PropertyMap properties{}, attributes{}, attribute_arrays{};
    std::uint64_t archive_id = 0;
    Hash controller_id = initialization::none;
    mutable std::shared_ptr<modifiers::ModifierObject> modifier{};
    std::array<std::function<void()>, 3> subscriptions{};
    std::function<void(Hash, NotificationTarget, Id)> yield_report{};
    std::function<void(Hash, NotificationTarget, Id)> population_report{};
    CityYieldEffects fallback{};
    Id per_unit_fallback = 0, per_building_fallback = 0, per_terrain_class_fallback = 0;

    Record(WorkerCityID, const religion::PlayerReligion&, initialization::GameSignals* = nullptr);
    Record(WorkerCityID, const religion::PlayerReligion&, const CityConstruction&);
    ~Record();
    Record(const Record&) = delete;
    Record& operator=(const Record&) = delete;
    void Initialize(const Parameters&);
    // Assign while constructing or loading a record, before roster insertion.
    void SetComponentID(Id owner, Hash id);
    [[nodiscard]] NotificationTarget GetComponentID() const;
    [[nodiscard]] Id GetOwner() const;
    [[nodiscard]] Hash GetID() const;
    [[nodiscard]] const PlotCoord& GetLocation() const;
    [[nodiscard]] Id GetLastBarbarianInvasionTurn() const;
    void SetLastBarbarianInvasionTurn(Id);
    [[nodiscard]] Id GetX() const;
    [[nodiscard]] Id GetY() const;
    [[nodiscard]] const Map::Plot* GetPlot(const Map&) const;
    [[nodiscard]] bool IsCapital() const;
    [[nodiscard]] bool IsCityState(const initialization::Initializer&) const;
    [[nodiscard]] bool IsHuman(const initialization::Initializer&) const;
    [[nodiscard]] bool IsAI(const initialization::Initializer&) const;
    [[nodiscard]] bool IsStateLocked(const initialization::Initializer&) const;
    [[nodiscard]] const CityBuildQueue& GetBuildQueue() const;
    [[nodiscard]] const CityDistricts& GetDistricts() const;
    [[nodiscard]] const DistrictWork* GetDistrict() const;
    [[nodiscard]] const CityBuildings& GetBuildings() const;
    CityBuildings& EditBuildings();
    [[nodiscard]] const CityGrowth& GetGrowth() const;
    [[nodiscard]] CityGrowth& EditGrowth();
    [[nodiscard]] CityTurnManager& EditTurnManager();
    [[nodiscard]] bool IsDelayedDeath() const;
    [[nodiscard]] const CityCitizens& GetCitizens() const;
    CityCitizens& EditCitizens();
    [[nodiscard]] const CityPower& GetPower() const;
    [[nodiscard]] const identity::CulturalIdentity& GetCulturalIdentity() const;
    [[nodiscard]] const religion::CityReligion& GetReligion() const;
    [[nodiscard]] const CityResources& GetResources() const;
    [[nodiscard]] CityResources& EditResources();
    [[nodiscard]] const CityGold& GetGold() const;
    [[nodiscard]] CityGold& EditGold();
    [[nodiscard]] const trade::CityTrade& GetTrade() const;
    [[nodiscard]] const CityCulture& GetCulture() const;
    [[nodiscard]] CityCulture& EditCulture();
    [[nodiscard]] const CityCombat& GetCombat() const;
    [[nodiscard]] CityCombat& EditCombat();
    [[nodiscard]] const plot_yield::PropertyMap& GetDynamicProperties() const;
    [[nodiscard]] plot_yield::PropertyMap& EditDynamicProperties();
    [[nodiscard]] std::shared_ptr<modifiers::ModifierObject> GetModifierObject() const;
    void SetModifierObject(std::shared_ptr<modifiers::ModifierObject>) const;
    void SubscribeToSignals(initialization::GameSignals*);
    void UnsubscribeFromSignals(bool has_game);
    void SetAiController(Hash id);

    void ChangeHousingPerDistrict(Id delta);
    [[nodiscard]] Id GetHousingPerDistrict() const;
    void ChangeEspionageDefenseBonus(Id delta);
    [[nodiscard]] Id GetEspionageDefenseBonus() const;
    void SetSettlerConsumePop(bool value);
    [[nodiscard]] bool GetSettlerConsumePop() const;
    void ChangePopulationUnitCreated(Id delta, Id unit);
    void SetPreventBypassOuterDefenses();
    void RemovePreventBypassOuterDefenses();
    void SetPreventMeleeAttackOuterDefenses();
    void RemovePreventMeleeAttackOuterDefenses();

    void ChangeBuildingProductionBonus(Id delta);
    void ChangeDistrictProductionBonus(Id delta);
    void ChangeUnitProductionBonus(Id delta);
    [[nodiscard]] Id GetBuildingProductionBonus() const;
    [[nodiscard]] Id GetDistrictProductionBonus() const;
    [[nodiscard]] Id GetUnitProductionBonus() const;
    void ChangeYieldModifierFromFaithCity(Id yield, Id delta);
    void ChangeYieldPerTerrainClassCities(Id yield, Id delta);
    void ChangeYieldPerDistrict(Id yield, Id delta);
    void ChangeYieldPerBuildingComplete(Id yield, Id delta);
    [[nodiscard]] Id GetYieldPerUnitComplete(Id yield) const;
    void ChangeExtraYieldPerPopulation(Id yield, Id delta_q8);
    [[nodiscard]] Id GetExtraYieldPerPopulation(Id yield) const;
    void ChangeYieldChangesBonusWithPowerModifier(Id yield, Id delta);
    [[nodiscard]] Id GetYieldChangesBonusWithPowerModifier(Id yield) const;
    [[nodiscard]] Id GetYieldModifierFromFaithCity(Id yield) const;
    void ChangeAllowIncomingRegionalStackingCount(Id yield, Id delta);
    void ChangeFollowerYieldModifier(Id yield, Id delta);
    void ChangeYieldChange(Id yield, Id delta);
    void GetCityYields(std::vector<GameAttribute>&) const;
    void GetCityBuildingYields(std::vector<BuildingYieldRow>&) const;
    void GetCityBuildingPotentialYields(std::vector<BuildingYieldRow>&, bool powered) const;
    void ChangeHousingFromStartingEraModifier(Id delta);
    void ChangeAmenitiesFromStartingEra(Id delta);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::CInstance
public:
    // XP2 declaration 0x286d0b0  stock constructor
    Record();
    // XP2 declaration 0x286d140
    // XP2 declaration 0x286d170
    virtual ~Record();  // virtual slot 0
    // No separate body
    virtual const char * GetName() const = 0;  // virtual slot 6
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::IInstance
public:
    // XP2 declaration 0x288cb70  stock constructor
    Record();
    // XP2 declaration 0x288cdc0
    // XP2 declaration 0x288ce30
    virtual ~Record();  // virtual slot 0
    // No separate body
    const Data::VariantMap & GetAttributes() const;
protected:
    // XP2 declaration 0x288cf10
    virtual void InitializePostLoad();  // virtual slot 5
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Instance
public:
    // XP2 declaration 0x2894350
    virtual ~Record();  // virtual slot 0
    // XP2 declaration 0x2894370
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2894380
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // No separate body
    Data::VariantMap & EditAttributes();
    // XP2 declaration 0x2894b30
    virtual const char * GetName() const;  // virtual slot 6
    // XP2 declaration 0x2894b40
    const GameCore::LocalizationString & GetLocalizedName() const;
    // XP2 declaration 0x2894c30
    void SetLocalizedName(const GameCore::LocalizationString & szName);
    // XP2 declaration 0x2898500
    bool RestoreVisualState();
    // XP2 declaration 0x2898630
    bool RestoreVisibility();
    // XP2 declaration 0x2897460
    void SetYieldModifier(GameCore::YieldTypes eYield, int iValue);
    // XP2 declaration 0x21d5240
    int GetYieldModifier(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2897520
    void SetFollowerYieldModifier(GameCore::YieldTypes eYield, int iValue);
    // No separate body
    int GetFollowerYieldModifier(GameCore::YieldTypes) const;
    // XP2 declaration 0x28975e0
    void SetYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield, GameCore::FixedPoint xValue);
    // XP2 declaration 0x28976c0
    void SetYieldChange(GameCore::YieldTypes eYield, int iValue);
    // No separate body
    int GetYieldChange(GameCore::YieldTypes);
    // No separate body
    void SetHousingPerDistrict(int);
    // No separate body
    void SetYieldPerDistrict(GameCore::YieldTypes, int);
    // No separate body
    int GetYieldPerDistrict(GameCore::YieldTypes);
    // No separate body
    void SetExtraYieldPerPopulation(GameCore::YieldTypes, GameCore::FixedPoint);
    // No separate body
    int GetMaxUnitLevel() const;
    // XP2 declaration 0x2422c30
    void ChangeMaxUnitLevel(int iDelta);
    // No separate body
    GameCore::FixedPoint GetUnitExperienceModifier() const;
    // No separate body
    void ChangeUnitExperienceModifier(GameCore::FixedPoint);
    // No separate body
    int GetYieldPerTerrainClassCities(GameCore::YieldTypes) const;
    // XP2 declaration 0x24200c0  stock game-access
    GameCore::City::Districts & EditDistricts();
    // XP2 declaration 0x2898730  stock game-access
    GameCore::District::Instance & EditDistrict();
    // XP2 declaration 0x1fe4890  stock game-access
    GameCore::City::BuildQueue & EditBuildQueue();
    // XP2 declaration 0x2420430  stock game-access
    GameCore::City::Religion & EditReligion();
    // XP2 declaration 0x2420510  stock game-access
    GameCore::City::Trade & EditTrade();
    // XP2 declaration 0x2428490  stock game-access
    GameCore::City::CulturalIdentity & EditCulturalIdentity();
    // XP2 declaration 0x242b310  stock game-access
    GameCore::City::Power & EditPower();
    // No separate body
    const GameCore::City::TurnManager & GetTurnManager();
    // XP2 declaration 0x21274c0
    GameCore::AI::CityBuild & EditCityBuildAI();
    // XP2 declaration 0x1fcd170
    const GameCore::AI::CityBuild & GetCityBuildAI() const;
    // XP2 declaration 0x2717930
    bool HasCityBuildAI() const;
    // XP2 declaration 0x1fe4b70
    void SetCityBuildAI(GameCore::AI::CityBuild * ai);
    // XP2 declaration 0x20214b0
    GameCore::IDType GetAiController() const;
    // XP2 declaration 0x28bcfb0
    FAutoArchive & GetAutoArchive();
    // XP2 declaration 0x2898780
    void PostAutoArchiveCreate();
#endif // XP2 scaffold
};

struct CityHexspace {
    [[nodiscard]] static std::uint32_t ComputePlotsFromRadius(Id radius);
    [[nodiscard]] static std::uint32_t GetNumPlots();
    [[nodiscard]] static const Map::Plot* GetPlotFromCenterLocation(const Map&, PlotCoord, Id index);
    [[nodiscard]] static const Map::Plot* GetPlotFromCityIndex(const Map&, const Record&, Id index);
    [[nodiscard]] static const Map::Plot* EditPlotFromCenterLocation(appeal::Instance&, PlotCoord, Id index);
    [[nodiscard]] static const Map::Plot* EditPlotFromCityIndex(appeal::Instance&, const Record&, Id index);
    [[nodiscard]] static Id GetCityIndexFromPlot(PlotCoord center, PlotCoord target, Id width, Id height,
        bool wrap_x, bool wrap_y);
    [[nodiscard]] static Id GetCityIndexFromPlot(const Map&, const Record&, PlotCoord);
    [[nodiscard]] static Id GetCityIndexFromPlot(const Map&, const Record&, const Map::Plot&);
    [[nodiscard]] static const Map::Plot* FindClosestCityPlot(const plot_yield::Rules&, const Record&, PlotCoord);
    [[nodiscard]] static const Map::Plot* EditClosestCityPlot(appeal::Instance&, const Record&, PlotCoord);
};

struct Player {
    using List = std::map<Hash, Record, initialization::SlotOrder>;
    List cities{};
    Hash peak = 0, serial = 0;
    // The back is the free-list head. Blocks append eight ascending slots.
    Hash slot_capacity = 0, peak_slot = 0;
    std::deque<std::uint16_t> free_slots{};
    [[nodiscard]] Hash Capacity() const;
    [[nodiscard]] Hash Size() const;
    [[nodiscard]] Hash FreeSize() const;
    [[nodiscard]] Hash BeginFreeEntryIndex() const;
    [[nodiscard]] Hash NextFreeEntryIndex(Hash index) const;
    [[nodiscard]] Id GetLastIndex() const;
    [[nodiscard]] const Record* GetAtIndex(Id index) const;
    [[nodiscard]] const Record* BeginIndex(Id& cursor) const;
    [[nodiscard]] const Record* NextIndex(Id& cursor) const;
    void Destroy();
    void Reserve(Hash count);
    Record* AddAt(Hash id, const religion::PlayerReligion&, const CityConstruction& = {});
    Record* CreateAt(Hash id, const religion::PlayerReligion&, const CityConstruction& = {});

    // Storage behind the player production manager's borrowed queue span.
    std::vector<CityBuildQueue*> queues{};
    PlayerBuildingProduction* production = nullptr;
    void RefreshQueues();
    void AddBlock();
    Record* Add(Id owner, const religion::PlayerReligion&, const CityConstruction& = {});
    void Remove(Hash id);
    Id home_continent = -1, extra_off_continent = 0, modified_tiles = 0;
    std::vector<Id> continents{};
    bool fresh_water_housing = false, annex_with_tokens = false;
    Id most_tokens = 0;
    std::map<Id, Id> tokens{};
    initialization::Player* owner = nullptr;
    [[nodiscard]] const initialization::Player& GetPlayer() const;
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

struct ExpelOptions {
    using Failure = std::function<Id(StartingUnit*, PlotCoord, ExpelOptions*)>;
    using Check = std::function<bool(ExpelOptions*, const Map::Plot*, const StartingUnit*,
                                     const initialization::UnitType*)>;
    Id mode, filter, reason;
    Failure failure{};
    Check check{};
    NotificationTarget expeller{-1, 0, UINT32_MAX}, expelled{-1, 0, UINT32_MAX};
    ExpelOptions();
    void Clear();

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Rules::Placement::ExpelOptions
public:
    // XP2 declaration 0x2882f80
    ~ExpelOptions();
    // No separate body
    ExpelOptions(c6::found_city::ExpelOptions::FailureAction);
    // XP2 declaration 0x2bf1080
    void SetExpeller(GameCore::Player::ComponentID kSetTo);
    // No separate body
    void SetExpellee(GameCore::Player::ComponentID);
    // No separate body
    void SetReason(c6::found_city::ExpelOptions::ExpelReason);
    // XP2 declaration 0x2bf1090
    void SetFailureAction(c6::found_city::ExpelOptions::FailureAction eSetTo);
#endif // XP2 scaffold
};

// Per-game city stores, shared map queries, definitions and subscriber hooks.
// The initializer supplies the map, player lists, turn, configuration and RNG.
struct World {
    initialization::StartingGrants& grants;
    religion::GameReligion& religions;
    std::map<Id, Player> players{};
    std::vector<Plot> plots{};
    std::map<Id, Id> landmass_sizes{};
    // Zero is the reserved default. Attribute data stays on the plot.
    Hash next_attribute = 1;
    std::vector<std::uint16_t> free_attributes{};
    Hash yield_serial = 0;
    std::shared_ptr<PlotYieldBindings> plot_modifiers{};
    PlotYieldBindings& PlotModifiers();
    plot_yield::Rules* yield_rules = nullptr;
    plot_yield::PlotEffects preview_effects{};
    terrain::Builder* terrain_builder = nullptr;
    climate::Manager* lowlands = nullptr;
    appeal::Instance* appeal = nullptr;
    std::vector<PlotYieldEffect> yield_effects{};
    std::function<void(const PlotYieldEffect&)> yield_added{}, yield_destroyed{};
    std::function<void(Id player, Id plot, Id delta)> visibility{};
    std::function<void(PlotCoord, Id previous)> owner_report{}; // 0xf4fe1b62
    std::function<void(PlotCoord, std::optional<WorkerCityID> current,
        std::optional<WorkerCityID> prior)> owner_signal{}; // Game +0x1128
    std::function<void(Hash event, WorkerCityID, PlotCoord)> plot_report{};
    std::function<void(WorkerCityID, Id state)> revealed_report{}; // 0x1d355e83
    std::function<void(Id, Record&, const Map::Plot&, std::optional<WorkerCityID>)> annex_signal{};
    std::function<void(PlotCoord, ExpelOptions&)> expel{};
    std::function<void(Hash, const StartingUnit&, PlotCoord)> notify{};
    std::map<Id, Feature> features{};
    std::set<Id> founders{}, auto_spread{}, capturable_improvements{};
    std::set<Hash> annex_with_gold{initialization::major}; // Civilization levels with permission.
    std::map<Hash, Id> starting_tiles{};
    std::map<Id, Era> eras{}; // StartEra entries keyed by configured era index.
    Id minimum_range = 3, center_district = -1, game_era = 0;
    std::vector<bool> capital_buildings{};
    std::vector<UnitBuildingPrerequisite> unit_building_prerequisites{};
    BuildingStats* stats = nullptr;
    bool unserializing = false;
    const identity::Context* identities = nullptr;
    city_transfer::World* transfers = nullptr; // Bound alongside identities by RefreshViews.
    std::function<std::string(Id, bool, PlotCoord)> generate_name{};
    std::function<void(const std::string&)> mark_name{};
    std::function<void(Hash, NotificationTarget)> city_report{};
    std::function<WorkerInputs(Record&)> workers{};
    PlotInfluenceParameters plot_influence{};
    Id barbarian_camp = -1; // Resolved improvement index when no builder is bound.
    std::function<std::vector<Id>(const Record&)> buyable{};
    // Plot index in the last argument. -1 when no plot is involved.
    std::function<void(Step, Record*, StartingUnit*, Id)> dispatch{};
    std::function<PromoteUnit*(Id owner)> find_promotion{};
    // Report location identifies the prior city or district in the map.
    std::function<void(Hash event, initialization::Occupant, PlotCoord)> removal_report{};

    // The host creates and initializes the owner's optional city build component.
    std::function<std::optional<Hash>(Record&, bool loading)> create_city_build_ai{};
    std::function<void(const Record&)> check_no_city_references{};
    std::function<void(Id, std::optional<Hash>)> destroy_city_build_ai{};

    [[nodiscard]] Id GetStartingCapitalPopulation() const;
    [[nodiscard]] Id GetStartingOtherPopulation() const;
    [[nodiscard]] Id GetStartingCapitalHousing() const;
    [[nodiscard]] Id GetStartingOtherHousing() const;
    [[nodiscard]] Id GetStartingCapitalAmenities() const;
    [[nodiscard]] Id GetStartingOtherAmenities() const;
    [[nodiscard]] Id GetNumTiles() const;
    [[nodiscard]] const Record* GetOriginalCapitalCity(Id owner) const;
    [[nodiscard]] Record* EditOriginalCapitalCity(Id owner);
    [[nodiscard]] Id GetGameAverageCitySize() const;
    [[nodiscard]] bool CanSetOriginalCapital(Id owner) const;
    [[nodiscard]] std::optional<WorkerCityID> FindCityWithinMinimumDistanceToCity(
        const Map::Plot&) const;
    void EnumerateCityMinimumDistancePlots(const Record*, const Map::Visitor&) const;
    [[nodiscard]] bool IsValidFoundLocation(Id owner, Id x, Id y) const;
    [[nodiscard]] bool IsValidFoundLocation(Id owner, PlotCoord) const;
    [[nodiscard]] bool IsValidLocation(const Record&, Id x, Id y) const;
    [[nodiscard]] Id GetNumStartingPlots(const Record*) const;
    [[nodiscard]] bool IsCoastalLand(const Map::Plot&, Id minimum) const;
    [[nodiscard]] bool IsValidForDomain(const Map::Plot&, Id domain) const;
    void SetValidDomains(const Map::Plot&);
    void RestoreValidDomainData();
    [[nodiscard]] const Plot& GetCityAttributes(const Map::Plot&) const;
    [[nodiscard]] const Plot& GetAttributes(const Map::Plot*) const;
    [[nodiscard]] const Plot& GetAttributes(Id index) const;
    [[nodiscard]] const Plot& GetAttributes(Id x, Id y) const;
    [[nodiscard]] const Plot& GetAttributes(PlotCoord) const;
    Plot& EditAttributes(const Map::Plot*);
    Plot& EditAttributes(Id index);
    Plot& EditAttributes(Id x, Id y);
    Plot& EditAttributes(PlotCoord);
    [[nodiscard]] static PlotCoord GetLocation(const Record*);
    [[nodiscard]] static PlotCoord GetLocation(const DistrictWork*, const Map&);
    [[nodiscard]] static NotificationTarget GetComponentID(const Record*);
    [[nodiscard]] static NotificationTarget GetComponentID(const DistrictWork*, const plot_yield::Rules&);
    [[nodiscard]] static std::string_view GetName(const Record*);
    [[nodiscard]] std::string_view GetOwnerCivilizationAdjective(const DistrictWork*) const;
    [[nodiscard]] Id GetWorkerCount(const Map::Plot&) const;
    [[nodiscard]] bool IsBeingWorked(const Map::Plot&) const;
    Plot& EditCityAttributes(const Map::Plot&);
    void ClearCityAttributes(const Map::Plot&);
    void SetOwner(const Map::Plot&, Id player, Hash city);
    void BindPlotYields(plot_yield::Rules&);
    [[nodiscard]] std::vector<Id> BuyablePlots(const Record&);
    [[nodiscard]] const plot_yield::PlotYieldData* GetPlotYields(Hash id) const;
    void ReplacePlotYields(const Map::Plot&, const Record&);
    Hash AddPlotYields(const Map::Plot&, const Record&, Id improvement);
    void RemovePlotYields(Hash id);
    void SetPurchasedByCity(PlotCoord, Id owner, Hash city);
    void SetWorkingCity(PlotCoord, Id owner, Hash city);
    Id AnnexFailure(const StartingUnit*, PlotCoord) const;
    void AnnexPlot(Record&, PlotCoord);
    void AnnexPlot(Record&, Id index);
    [[nodiscard]] WorkerInputs Workers(Record&) const;
    [[nodiscard]] BorderExpansion CultureBorders(Record&);
    [[nodiscard]] bool HasDistrict(const Record&) const;
    void ReportMinimumDistance(const Record&, const Map::Plot&) const;
    void StartingBuildings(Record&, PlotCoord, Id district);
    static void RecomputeAllCosts(PlayerDistrictProduction&);
    void AcquireRingPlot(Record&, const Map::Plot&, Id& remaining);
    void AcquirePlots(Record&, Id count, bool include_ring);
    void OnPlayerGaveInfluenceToken(Record*, Id sender, Id count);
    void DoFoundCity(Record&);
    void Initialize(Record&, const Parameters&);
    Record* Create(Id owner, const Parameters&);
    Record* Create(Id owner, const Parameters&, PlotCoord, bool transfer);
    bool Set(Record&, PlotCoord, bool transfer);
    bool Set(Record&, Id x, Id y, bool transfer);
    void SetName(Record&, const char*);
    void SetAsOriginalCapital(Record&, bool);
    void SetAsCapital(Record&, bool);
    void AddPalace(Record&);
    void Remove(StartingUnit&);
    void RemoveUnit(Id owner, movement::Id formation, movement::Id unit);
    void DestroyFormation(Id owner, std::optional<movement::Id> formation);
    void DelayedDestroy(StartingUnit*);
    // Call only after releasing references to the unit and its formation.
    void Destroy(StartingUnit*);

private:
    friend struct FoundCity;
    [[nodiscard]] const Era* StartingEra() const;
    [[nodiscard]] const Feature* Removable(const Plot&) const;
    [[nodiscard]] const Map& Geometry() const;
    [[nodiscard]] const Map::Plot* Near(const Map::Plot&, Id dq, Id dr) const;
    void Signal(Step, Record*, StartingUnit* = nullptr, Id plot = -1);
    Hash AddPlotYields(const Map::Plot&, WorkerCityID, Id improvement);
    friend struct PlotYieldBindings;
    plot_yield::Rules* YieldRules() const;
    void ClearFeature(const Map::Plot&, Record*, StartingUnit*);
    void PublishYield(const PlotYieldEffect&);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Placement
public:
    // No separate body
    static c6::found_city::World::PLACEMENT_RESULT IsValidLocation(GameCore::City::Instance *, const GameCore::PlotCoord &);
#endif // XP2 scaffold
};

struct FoundCity : skip_turn::BaseHandler {
    static std::unique_ptr<FoundCity> Create(World& world);
    static bool Register(unit_operations::Registry&, World& world);
    World& world;
    // Optional native preview result map. Only key 0x947248c1 is written.
    std::map<Hash, Id>* results;
    explicit FoundCity(World&, std::map<Hash, Id>* = nullptr);
    [[nodiscard]] static Hash GetOperationHash();
    bool CanStart(const skip_turn::Manager&, const skip_turn::Operation&,
                  std::optional<PlotCoord>, bool visible_only) const override;
    void Start(skip_turn::Manager&, const skip_turn::Node&, skip_turn::StartData&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::FoundCity
public:
    // XP2 declaration 0x2d9e7c0
    virtual ~FoundCity();  // virtual slot 0
    // XP2 declaration 0x2d9e140
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9e6f0
    static bool MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest);
#endif // XP2 scaffold
};

} // namespace c6::found_city

#if 0 // XP2 scaffold
// GameCore::City::Placement::Parameters
namespace GameCore::City {
struct Placement::Parameters {
public:
    GameCore::PlotCoord m_kWhere;  // offset 0x0
    // XP2 declaration 0x263d9b0
    Parameters();
    // No separate body
    Parameters(int, int);
    // XP2 declaration 0x28bcf00
    Parameters(const GameCore::PlotCoord & kWhere);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::Initializer
namespace GameCore::Player {
class Initializer {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameEffects::PlotYieldData
namespace GameEffects {
class PlotYieldData {
public:
    // XP2 declaration 0x23f1c80
    PlotYieldData(const GameCore::Map::Plot::Instance * pPlot, const GameCore::City::Instance * pCity, GameCore::ImprovementTypes eImprovementOverride);
    // XP2 declaration 0x243d770
    ~PlotYieldData();
    // No separate body
    PlotYieldData(const GameEffects::PlotYieldData &);
    // No separate body
    PlotYieldData(GameEffects::PlotYieldData &&);
    // No separate body
    GameEffects::PlotYieldData & operator=(const GameEffects::PlotYieldData &);
    // No separate body
    GameEffects::PlotYieldData & operator=(GameEffects::PlotYieldData &&);
    // XP2 declaration 0x23f1ca0
    const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x23ee2e0  stock effect-adapter
    const GameCore::Map::Plot::Instance * GetPlot() const;
    // XP2 declaration 0x2342580  stock effect-adapter
    GameEffects::PlotIndex GetPlotIndex() const;
    // XP2 declaration 0x23ee420  stock effect-adapter
    GameCore::PlotCoord GetPlotLocation() const;
    // XP2 declaration 0x23f1ce0
    std::__1::vector<std::__1::tuple<GameCore::YieldTypes, int>, std::__1::allocator<std::__1::tuple<GameCore::YieldTypes, int> > > GetPlotYields() const;
private:
    const GameCore::City::Instance * m_pCity;  // offset 0x0
    const GameCore::Map::Plot::Instance * m_pPlot;  // offset 0x8
    const GameCore::ImprovementTypes m_eImprovementOverride;  // offset 0x10
    using YieldData = std::__1::tuple<GameCore::YieldTypes, int>;
    std::__1::vector<std::__1::tuple<GameCore::YieldTypes, int>, std::__1::allocator<std::__1::tuple<GameCore::YieldTypes, int> > > m_PlotYields;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameEffects::PlotYields
namespace GameEffects {
class PlotYields {
private:
    using Handle = uint32_t;
public:
    // XP2 declaration 0x23f1790  stock constructor
    PlotYields(GameEffects::Instance & gameEffects);
    // XP2 declaration 0x23f1810
    ~PlotYields();
    // No separate body
    PlotYields(const GameEffects::PlotYields &);
    // No separate body
    PlotYields(GameEffects::PlotYields &&);
    // No separate body
    GameEffects::PlotYields & operator=(const GameEffects::PlotYields &);
    // No separate body
    GameEffects::PlotYields & operator=(GameEffects::PlotYields &&);
    // XP2 declaration 0x23f1b40
    GameEffects::ModifierReferenceList GetModifiers(GameEffects::PlotYields::Handle handle);
private:
    GameEffects::Instance & m_GameEffects;  // offset 0x0
    uint m_Counter;  // offset 0x8
    GameEffects::SignalWithObject m_CollectionItemAddedEvent;  // offset 0x10
    std::__1::vector<unsigned int, GameEffects::Memory::Allocator<unsigned int> > m_ObjectHandles;  // offset 0x28
    GameEffects::ModifierObjectReferenceList m_Objects;  // offset 0x40
};
}
#endif // XP2 scaffold
