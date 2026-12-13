#pragma once

#include "c6/game_components.hpp"
#include "c6/geometry.hpp"
#include "c6/growth.hpp"
#include "c6/requirements.hpp"

#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <vector>

namespace c6 {
struct CityYields;
struct WorshipModifier {
    std::int32_t yield, percent;
    bool founder_only;
};
}
namespace c6::initialization { struct Player; struct StartingUnit; }
namespace c6::ranged_operations { struct PlayerWalls; }
namespace c6::religious_actions { struct Rules; }
namespace c6::world { struct Religion; }

namespace c6::religion {

using Id = std::int32_t;
using Q8 = std::int32_t;
inline constexpr Id none = -1;
inline constexpr std::uint32_t minor_level = 0xc2577075;

struct ReligionInCity {
    Id type = none;
    std::int32_t followers = 0;
    Q8 pressure = 0;
    Q8 remainder = 0;
    bool initiated = false;

    bool operator==(const ReligionInCity&) const = default;
};
using List = std::vector<ReligionInCity>;

struct BeliefDefinitions;
struct FoundingEffects;

struct ReligionData {
    Id type;
    Id founder;
    PlotCoord holy_city;
    bool awards_envoy = false;
    Id founded_turn = none;
    std::string custom_name{};
    std::vector<Id> beliefs{};
    std::vector<Id> enabled_buildings{};

    Id anyone_condemns_favor = 0;
    bool condemn_prohibited = false;
    bool auto_spreads = false;
    std::vector<Id> enabled_units{};
    Id envoy_pressure = 0;
    void SetAwardsEnvoyReligiousPressure(Id delta);
    [[nodiscard]] Id GetAwardsEnvoyReligiousPressure() const;
    [[nodiscard]] bool IsAutoSpreadsToNewCities() const;
    void SetAutoSpreadsToNewCities(bool);
    [[nodiscard]] bool IsAwardsEnvoy() const;
    void SetAwardsEnvoy(bool);
    [[nodiscard]] bool IsAnyoneCondemns() const;
    [[nodiscard]] Id GetAnyoneCondemnsFavor() const;
    void ChangeAnyoneCondemnsFavor(Id);
    [[nodiscard]] bool IsCondemnProhibited() const;
    void SetCondemnProhibited(bool);
    void SetCustomName(std::string name);
    [[nodiscard]] bool HasBelief(std::uint32_t index_or_hash, const BeliefDefinitions&) const;
    [[nodiscard]] Id GetNumBeliefs() const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::ReligionData
public:
    // XP2 declaration 0x28c55e0  stock constructor
    ReligionData(const GameCore::Game::ReligionData &);
    // XP2 declaration 0x28c56a0
    ~ReligionData();
    // XP2 declaration 0x2a19a20  stock constructor
    ReligionData(GameCore::Game::ReligionData &&);
    // XP2 declaration 0x2a19de0
    GameCore::Game::ReligionData & operator=(GameCore::Game::ReligionData &&);
    // XP2 declaration 0x2a1b070
    GameCore::Game::ReligionData & operator=(const GameCore::Game::ReligionData &);
    // XP2 declaration 0x2a15870  stock constructor
    ReligionData();
    // XP2 declaration 0x2a15920
    ReligionData(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes eFounder, bool bPantheon);
    // XP2 declaration 0x2a159f0
    String::Basic GetName() const;
    // XP2 declaration 0x2a15b00
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

// Existing read-only scenarios can borrow their initial rows. A game that
// starts editing takes its own copy so that additions preserve manager order.
class ReligionStore {
public:
    ReligionStore() = default;
    ReligionStore(std::span<const ReligionData> rows) : initial(rows) {}
    ReligionStore(const ReligionData* rows, std::size_t count) : initial(rows, count) {}
    template<std::size_t N>
    ReligionStore(const ReligionData (&rows)[N]) : initial(rows) {}
    [[nodiscard]] std::span<const ReligionData> Rows() const;
    std::vector<ReligionData>& Edit();

private:
    std::span<const ReligionData> initial{};
    std::vector<ReligionData> owned{};
};

struct CityReligion;
struct GameReligion;

enum class BeliefYieldType : Id {
    cities, followers, foreign_cities, foreign_followers, districts, cities_with_wonders
};

struct BeliefYield {
    BeliefYieldType kind;
    Id yield;
    std::int32_t amount;
    std::int32_t divisor;
    Id district = none;
};

struct FaithCity {
    std::uint32_t id;
    Q8 yield = 0;
    const CityYields* rates = nullptr;
};

struct FaithUnit {
    std::int32_t religious_strength;
    bool enabled_by_religion;
};

struct MajorDiplomacy {
    Id player;
    bool met;
    bool at_war_with_any_major;
};

// One player's inputs. Share the world turn manager's balance and pantheon
// state. City and major lists follow player and manager iteration order.
struct FaithInputs {
    world::Religion& world;
    bool is_human = false;
    bool accepts_notifications = false;
    bool in_anarchy = false;
    std::span<const FaithCity> cities{};
    std::span<const MajorDiplomacy> alive_majors{};
    // Indexed by definition ID.
    std::span<const FaithUnit> units{};
    std::span<const bool> buildings_enabled_by_religion{};
    Q8 tokens = 0;
    Q8 tributaries = 0;
    std::int32_t delegations = 0;
    std::int32_t embassies = 0;
    Q8 alliances = 0;
    Q8 unused_great_people_points = 0;
    Q8 tributaries_percent = 0;
    Q8 great_people_percent = 0;
};

struct FaithYield {
    Q8 base = 0;
    Q8 modifier_percent = 0;
};

enum class FaithItem { unit, building, district };
enum class FaithNotice : std::uint32_t {
    can_purchase = 0x0c0377c5, choose_pantheon = 0x9456ed4a,
    choose_religion = 0xa6fdd52e, choose_belief = 0x276cf66c
};
enum class FaithReport : std::uint32_t {
    balance = 0xbc4e7323, rate = 0x36053ec2
};

struct FaithEffects {
    virtual ~FaithEffects() = default;
    // Per-player build queue and gold manager queries. Costs are whole faith.
    virtual bool CanTrain(std::uint32_t city, Id unit) = 0;
    virtual bool CanConstruct(std::uint32_t city, Id building) = 0;
    virtual std::int32_t PurchaseCost(std::uint32_t city, FaithItem kind, Id type, Id formation) = 0;
    virtual void NotifyPurchase(Id player, FaithItem kind, Id type) = 0; // can_purchase
    virtual void Notify(Id player, FaithNotice) = 0;
    virtual void PurchaseSignal(Id player, Q8 projected, Q8 current) = 0;
    virtual void BalanceSignal(Id player, Q8 balance) = 0;
    virtual void Report(Id player, FaithReport) = 0; // Event group 0xb3495127
};

struct BeliefDefinitions {
    std::span<const std::uint32_t> hashes{};
    std::span<const std::uint32_t> class_hashes{}; // Indexed by belief.
    Id class_count = 0;
    [[nodiscard]] Id GetTypeIndex(std::uint32_t index_or_hash) const;
    [[nodiscard]] Id GetIndex(std::uint32_t index_or_hash) const;
};

struct PantheonEffects : FaithEffects {
    virtual void BeliefAdded(Id player, Id religion, Id belief) = 0;
    virtual void CityPantheonChanged(CityReligion&, Id previous, Id belief) = 0;
    virtual void ReportPantheon(Id player, Id belief) = 0; // 0x565abe26
    virtual void PantheonFounded(Id player, Id belief) = 0;
};

struct ReligiousAI {
    bool pantheon_pending = false;
    void ChoosePantheon();

#if 0 // XP2 scaffold
// GameCore::AI::Religious
public:
    // XP2 declaration 0x2172470
    ReligiousAI();
    // XP2 declaration 0x2172b00
    // XP2 declaration 0x2172c20
    virtual ~ReligiousAI();  // virtual slot 0
    // XP2 declaration 0x2171d60
    bool Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x2173190
    void InitializePostLoad();
    // XP2 declaration 0x2171ea0
    void InitializeBeliefAnalyzers();
    // XP2 declaration 0x21731e0
    void Uninitialize();
    // XP2 declaration 0x21733a0
    GameCore::BeliefTypes ChoosePantheonBelief() const;
    // XP2 declaration 0x21734a0
    bool TryPurchaseUnit(GameCore::City::Instance * city, GameCore::UnitTypes unit, GameCore::MilitaryFormationTypes eMilitaryFormation);
    // XP2 declaration 0x2173700
    bool TryPurchaseBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building);
    // XP2 declaration 0x21738a0
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2173990
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x2173ee0
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x21d6410
    bool IsReligionComplete() const;
    // XP2 declaration 0x20ddec0
    GameCore::ReligionTypes GetFavoredReligion() const;
    // XP2 declaration 0x2127fa0
    GameCore::FixedPoint YieldBonus(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2ca03e0
    void SetFavoredReligion(GameCore::ReligionTypes rel);
    // XP2 declaration 0x21738b0
    GameCore::PlotCoord GetBestCityForMissionary(const GameCore::Unit::Instance * missionary) const;
    // XP2 declaration 0x2183460
    FAutoArchive & GetAutoArchive();
    // XP2 declaration 0x21761c0
    void PostAutoArchiveCreate(GameCore::Player::Instance * owner);
private:
    // XP2 declaration 0x2172c40
    void InitializeArchive();
    // XP2 declaration 0x2172cb0
    void InitializeSignals();
    // XP2 declaration 0x2174cc0
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x21758a0
    void CalculateMissionaryMoves();
    // XP2 declaration 0x2174670
    void OnReligionCreated();
    // XP2 declaration 0x2174a00
    void OnReligiousBeliefAdded();
    // XP2 declaration 0x2174c80
    void OnReligionFounded(GameCore::PlayerTypes founder, GameCore::ReligionTypes religion);
    // XP2 declaration 0x2174bb0
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x2174c30
    bool ClaimedHeroes(GameCore::UnitTypes unit);
    // XP2 declaration 0x21760c0
    void LogBeliefAnalyzers();
    // XP2 declaration 0x2175d90
    void PurchaseGreatPeople();
#endif // XP2 scaffold
};

using GreatPersonActivated = requirements::Signal<const initialization::StartingUnit*, Id>;

struct PlayerReligion {
    Id id;
    std::uint32_t level = 0;
    bool is_major = true;
    Id suzerain = none;
    Id adopts_ally_religions = 0;
    Id ally_capital_as_holy_city = 0;
    Id holy_sites_as_holy_cities = 0;
    std::int32_t spread_distance = 10;
    std::int32_t spread_modifier = 0;
    Id spread_tech = none;
    std::int32_t tech_modifier = 0;
    bool has_spread_tech = false;

    Q8 faith_rate_change = 0;
    std::int32_t faith_per_peaceful_founder = 0;
    std::vector<BeliefYield> belief_yields{};
    ReligiousAI ai{};
    PlotCoord holy_city{-9999, -9999};
    Id great_person_founder = none;
    Id beliefs_earned = 0;
    Id natural_wonder_relic = 0;
    Id dispersal_faith = 0;
    Id launched_inquisition = 0;
    Id start_inquisition_charges = -1;
    Id combat_loss = 0;
    std::vector<Id> strength_by_religion{}; // Indexed by the religion definition collection.
    bool all_follower_beliefs = false;
    bool majority_founder_belief = false;
    Id faith_harvest = 0, faith_chop = 0, faith_barbarian_plunder = 0;
    Id building_discount = 0, trade_destination = 0, trade_origin = 0;
    Id great_person_pressure = 0;
    std::vector<WorshipModifier> worship_modifiers{};

    initialization::Player* parent = nullptr;
    const religious_actions::Rules* actions = nullptr;
    std::uint64_t archive_id = UINT32_MAX;
    std::function<void()> unsubscribe{};

    // The player and its action world stay bound until Uninitialize.
    void Initialize(initialization::Player&, const religious_actions::Rules&, GreatPersonActivated&,
                    ranged_operations::PlayerWalls&, std::size_t promotion_classes);
    void Uninitialize();
    void Reset(ranged_operations::PlayerWalls&, std::size_t promotion_classes);
    [[nodiscard]] const initialization::Player& GetPlayer() const;
    [[nodiscard]] initialization::Player& EditPlayer();
    [[nodiscard]] bool HasReligiousFoundingUnit(std::span<const bool> can_found) const;
    [[nodiscard]] Id GetGreatPersonFounder() const;
    void ChangeReligiousPressurePerGreatPersonActivated(Id delta);
    [[nodiscard]] Id GetReligiousPressurePerGreatPersonActivated() const;
    void OnGreatPersonActivated(const initialization::StartingUnit*, Id person) const;

    void ChangeFaithFromDispersal(Id delta);
    void ChangeFaithHarvestModifier(Id delta);
    [[nodiscard]] Id GetFaithHarvestModifier() const;
    void ChangeFaithChopModifier(Id delta);
    void SetNaturalWonderRelic(Id delta);
    void ChangeReligionBuildingDiscount(Id delta);
    [[nodiscard]] Id GetReligionBuildingDiscount() const;
    [[nodiscard]] Id GetWorshipBuilding(const GameReligion&) const;
    void AddReligiousBuildingModifier(Id yield, Id percent, bool founder_only);
    void SetTreatHolySitesAsHolyCities(bool);
    [[nodiscard]] bool TreatHolySitesAsHolyCities() const;
    void SetTreatAllyCapitalAsHolyCity(bool);
    [[nodiscard]] bool TreatAllyCapitalAsHolyCity() const;
    void ChangeSpreadTradeRoutePressureDestinationModifier(Id delta);
    void ChangeSpreadTradeRoutePressureOriginModifier(Id delta);
    [[nodiscard]] Id GetSpreadTradeRoutePressureDestinationModifier() const;
    [[nodiscard]] Id GetSpreadTradeRoutePressureOriginModifier() const;
    [[nodiscard]] bool GainsAllFollowerBeliefs() const;
    void SetGainsAllFollowerBeliefs(bool);
    [[nodiscard]] bool GainsFounderBeliefOfMajorityReligion() const;
    void SetFounderBeliefOfMajorityReligion(bool);
    [[nodiscard]] bool AdoptsAllyFoundedReligions() const;
    void SetAdoptsAllyFoundedReligions(bool);
    [[nodiscard]] bool IsReligionCreatedBy(Id type, Id founder, const GameReligion&) const;
    void SetSpreadModifier(Id amount, Id technology, Id extra);
    void ChangeSpreadDistance(Id delta);
    [[nodiscard]] Id GetSpreadDistance() const;
    void ChangeUnitsReligionStrengthByReligion(Id index, Id delta);
    [[nodiscard]] Id GetUnitsReligionStrengthByReligion(Id type, Id index) const;
    [[nodiscard]] Id GetCombatLoss() const;
    void ChangeCombatLoss(Id);
    [[nodiscard]] bool HasLaunchedInquisition() const;
    void SetLaunchedInquisition(bool);
    [[nodiscard]] Id GetStartInquisitionCharges() const;
    void SetStartInquisitionCharges(Id);
    [[nodiscard]] Id GetFaithFromDispersal() const;

    [[nodiscard]] Id GetNaturalWonderRelic() const;

    [[nodiscard]] CityReligion* GetHolyCity(const GameReligion&) const;
    void SetHolyCity(CityReligion*, FoundingEffects&);
    void SetGreatPersonFounder(Id individual);
    [[nodiscard]] Id GetNumBeliefsEarned() const;
    void ChangeNumBeliefsEarned(Id delta, const GameReligion&, FoundingEffects&);

    void DoReligion(const GameReligion&, const FaithInputs&, FaithEffects&);
    void SetFaithBalance(Q8 balance, world::Religion&, FaithEffects&);
    void ChangeFaithBalance(Q8 delta, world::Religion&, FaithEffects&);
    [[nodiscard]] Q8 GetFaithRateChange() const;
    void SetFaithRateChange(Q8 rate, FaithEffects&);
    void ChangeFaithRateChange(Q8 delta, FaithEffects&);
    void SetPantheon(Id belief, world::Religion&);
    [[nodiscard]] bool CanCreatePantheon(bool check_faith, const GameReligion&,
        const world::Religion&) const;
    void CheckNotifications(const GameReligion&, FaithEffects&) const;
    void CheckNewPurchases(Q8 delta, const FaithInputs&, FaithEffects&) const;
    [[nodiscard]] bool CanAffordUnit(std::uint32_t city, Id unit, Id formation,
        const FaithInputs&, FaithEffects&) const;
    [[nodiscard]] bool CanAffordBuilding(std::uint32_t city, Id building,
        const FaithInputs&, FaithEffects&) const;
    [[nodiscard]] bool CanAffordDistrict(std::uint32_t city, Id district,
        const FaithInputs&, FaithEffects&) const;
    [[nodiscard]] bool CanAffordPlot(std::uint32_t city, PlotCoord&) const;
    [[nodiscard]] FaithYield CalculateFaithYield(const GameReligion&, const FaithInputs&) const;
    [[nodiscard]] Q8 GetFaithYield(const GameReligion&, const FaithInputs&) const;
    void AddBeliefYield(BeliefYieldType, Id yield, std::int32_t amount,
        std::int32_t divisor, Id district = none);
    [[nodiscard]] Q8 GetYieldFromBeliefs(Id yield, const GameReligion&) const;
    void ChangeFaithPerPeacefulReligionFounder(std::int32_t delta);
    [[nodiscard]] std::int32_t GetFaithFromPeacefulReligionFounders(
        const GameReligion&, std::span<const MajorDiplomacy> alive_majors) const;
    [[nodiscard]] Id GetReligionInMajorityOfCities(const GameReligion&) const;
    void SpreadReligionFromOneCity(Id type, const CityReligion* source, const GameReligion&) const;
    void SpreadMyReligion(const GameReligion&) const;

    [[nodiscard]] bool HasCreatedReligion(const GameReligion&) const;
    [[nodiscard]] Id GetReligionTypeCreated(const GameReligion&) const;
    [[nodiscard]] std::int32_t GetSpreadModifier() const;
    [[nodiscard]] Q8 GetAdjacentCityReligiousPressure(Id type, const CityReligion& source,
        const CityReligion& target, const GameReligion&) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::Religion
public:
    // XP2 declaration 0x2b5d9b0  stock constructor
    PlayerReligion(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2b5e670
    ~PlayerReligion();
    // No separate body
    int GetFaithChopModifier() const;
    // No separate body
    int GetFaithBarbarianPlunderModifier() const;
    // No separate body
    void ChangeFaithBarbarianPlunderModifier(int);
#endif // XP2 scaffold
};

struct ReligionStats {
    const PlayerReligion& owner;
    const GameReligion& game;

    [[nodiscard]] std::int32_t GetNumCitiesFollowingReligion(bool founded_only) const;
    [[nodiscard]] std::int32_t GetNumFollowers(bool founded_only, bool include_minorities) const;
    [[nodiscard]] std::int32_t GetNumForeignCitiesFollowingReligion(bool founded_only) const;
    [[nodiscard]] std::int32_t GetNumForeignFollowers(bool founded_only) const;
    [[nodiscard]] std::int32_t GetNumDistrictsFollowingReligion(Id district, bool founded_only) const;
    [[nodiscard]] std::int32_t GetNumCitiesFollowingReligionWithWonder(bool founded_only) const;
};

struct Site {
    bool allows_holy_city;
    bool present; // HasDistrict(type, true, false) or HasBuilding(type)
};

// The parent and its referenced city and player must outlive the component.
struct CityView {
    const City& city;
    const PlayerReligion& owner;
    PlotCoord location;
    std::span<const Site> districts{};
    std::span<const Site> buildings{};
    std::int32_t project_modifier = 0; // Active Project_XP2 row, zero if absent.
    // GetNumDistrictsOfType(type, true, true) by district ID. Missing means zero.
    std::span<const std::int32_t> district_counts{};
    bool has_wonder = false;
};

struct Effects {
    virtual ~Effects() = default;
    virtual void GiveFreeTokenToPlayer(Id sender, Id recipient) = 0;
    virtual void CityChangedReligion(CityReligion&, Id previous, Id current) = 0;
    virtual void ReportReligion(const CityReligion&, Id current) = 0; // 0x51c84cba
    virtual void PlayerSignal(Id responsible, Id owner, Id current) = 0;
    virtual void SetHasCityConvertedBy(Id owner, Id responsible, const CityReligion&) = 0;
    virtual void ReportFollowers(const CityReligion&) = 0; // 0x99e85ec6

    // True on a matching alliance definition (hash 0xd71225de) between founders.
    virtual bool ReligiousAlliance(Id first, Id second) const = 0;
    // Pressure from source to target. A reverse route originates at the target.
    // Return zero if the requested directed route does not exist.
    virtual Q8 TradePressure(const CityReligion& source, const CityReligion& target,
        Id type, bool reverse) const = 0;
};

struct Rules {
    std::int32_t atheism_per_pop = 50;
    std::int32_t holy_city_per_pop = 200;
    std::int32_t adjacent_per_turn = 1;
    std::int32_t holy_city_multiplier = 4;
    std::int32_t holy_site_multiplier = 2;
    std::int32_t adjacent_distance = 10;
    std::int32_t speed_percent = 100;
    bool found_pantheons = true;
    bool found_religions = true;
    Id faith_yield = 5;
    Id pantheon_min_faith = 25;

    [[nodiscard]] Q8 AdjustForGameSpeedInverted(Q8 amount) const;
};

struct GameReligion {
    const Map& map;
    Effects& effects;
    Rules rules{};
    ReligionStore religions{};
    // Player order, then city order, for each manager query.
    std::span<CityReligion* const> alive_cities{};
    std::span<CityReligion* const> ever_alive_cities{};
    std::int32_t minimum_faith_next_pantheon = 25;
    std::span<const Id> ever_alive_players{};
    BeliefDefinitions beliefs{};
    std::span<const std::uint32_t> religion_hashes{};

    // Binds the pantheon selector owned by the world turn manager.
    world::Religion* world = nullptr;
    requirements::Signal<Id, Id> pantheon_founded{};
    requirements::Signal<Id, Id, Id> belief_added{};
    requirements::Signal<Id, Id> inquisition_launched{}, religion_founded{};
    requirements::Signal<const CityReligion*, Id, Id> city_changed_religion{};
    void Initialize(world::Religion&);
    void Reset();
    void Uninitialize();

    [[nodiscard]] std::span<const ReligionData> GetReligions() const;
    [[nodiscard]] ReligionData* EditReligionCreatedByPlayer(Id player);
    void FoundReligion(const PlayerReligion&, std::uint32_t religion, const char* name,
                       Id turn, FoundingEffects&);
    void AddBelief(Id player, std::uint32_t belief, FoundingEffects&);
    void UpdateCitiesInReligion(Id type) const;
    void AddBuilding(Id type, Id building);
    void AddUnit(Id type, Id unit);
    [[nodiscard]] bool IsEnabledByThisReligion(Id type, Id building) const;
    [[nodiscard]] bool IsUnitEnabledByThisReligion(Id type, Id unit) const;
    [[nodiscard]] bool IsInSomeReligion(Id belief) const;
    [[nodiscard]] bool HasBeliefEachType(Id type, const PlayerReligion&) const;
    [[nodiscard]] bool HasBeliefOfClass(std::uint32_t class_hash, Id type) const;
    [[nodiscard]] bool IsNewTypeForReligion(Id belief, Id type) const;

    [[nodiscard]] bool IsInSomePantheon(Id belief, const world::Religion&) const;
    void UpdatePlayerCities(Id player) const;
    void FoundPantheon(PlayerReligion&, std::uint32_t belief, world::Religion&, PantheonEffects&) const;

    [[nodiscard]] std::int32_t GetMinimumFaithNextPantheon() const;
    void UpdateNextReligionForCities() const;

    [[nodiscard]] ReligionData* EditReligion(Id type);
    [[nodiscard]] const ReligionData* GetReligion(Id type) const;
    [[nodiscard]] const ReligionData* GetReligionCreatedByPlayer(Id player) const;
    void MarkNearbyCitiesDirty(PlotCoord location) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::Religion
public:
    // XP2 declaration 0x2a15c30  stock game-access
    static const GameCore::Game::Religion & Get();
    // XP2 declaration 0x2a15cf0
    static GameCore::Game::Religion * CreateComponent();
    // No separate body
    const GameCore::Game::Instance & GetParent() const;
    // No separate body
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2a15d60  stock constructor
    GameReligion();
    // XP2 declaration 0x2a15f30
    // XP2 declaration 0x2a15f80
    virtual ~GameReligion();  // virtual slot 0
    // No separate body
    GameReligion(const GameCore::Game::Religion &);
    // No separate body
    GameCore::Game::Religion & operator=(const GameCore::Game::Religion &);
    // No separate body
    void SetMinimumFaithNextPantheon(int);
    // XP2 declaration 0x2a16e70
    bool HasBeenFounded(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2a170a0
    bool IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;
private:
    // XP2 declaration 0x2a17120
    int GetNumBeliefsOfClass(unsigned int uiClassHash, GameCore::ReligionTypes eReligion) const;
#endif // XP2 scaffold
};

// Local factory binding for the GameReligion entry in components::Game.
struct GameReligionComponent final : components::Component {
    GameReligion& game;
    world::Religion& world;
    static GameReligionComponent* Edit(components::Game&);
    static void RegisterComponent(components::Game&, const char*, components::Factory);
    GameReligionComponent(GameReligion& game, world::Religion& world) : game(game), world(world) {}
    void Initialize() override { game.Initialize(world); }
    void Uninitialize() override { game.Uninitialize(); }
};

struct CityReligion {
    const CityView* parent = nullptr;
    List entries{};
    Id majority = none;
    Id previous_majority = none;
    Id next = none;
    std::int32_t turns = 0;
    std::int32_t pressure_modifier = 0;
    bool ignore_pressure = false;
    bool ignore_combat = false;
    Id religious_combat_bonus = 0;
    Id extra_religious_heal = 0;
    Id extra_promotions = 0;
    void ChangeNumExtraPromotions(Id delta);
    [[nodiscard]] Id GetNumExtraPromotions() const;
    void ChangeExtraReligiousHeal(Id delta);
    [[nodiscard]] Id GetExtraReligiousHeal() const;
    void ChangeReligiousCombatBonus(Id delta);
    [[nodiscard]] Id GetReligiousCombatBonus() const;
    [[nodiscard]] bool IsReligionIgnoreCombat() const;
    void SetReligionIgnoreCombat(bool);

    void Initialize(const CityView&);
    void Uninitialize();
    [[nodiscard]] const CityView& GetCity() const;
    [[nodiscard]] const PlayerReligion& GetPlayer() const;
    void DoConquest(Id previous, Id responsible, const CityView&, const GameReligion&);
    [[nodiscard]] Id GetActivePantheon(const world::Religion&) const;
    [[nodiscard]] Id GetMajorityReligion() const;
    void SetMajorityReligion(Id type);
    [[nodiscard]] std::int32_t GetNumFollowers(Id type) const;
    static bool MatchesInitiationQuery(Id type, const ReligionInCity&);
    static bool MatchesInitiationUpdate(Id type, const ReligionInCity&);
    [[nodiscard]] bool HasBeenInitiated(Id type) const;
    void SetInitiated(Id type, bool initiated);
    [[nodiscard]] bool CanConvert(const GameReligion&) const;
    [[nodiscard]] Id ComputeReligiousMajority(const GameReligion&, const List* list = nullptr) const;
    // The population on parent->city must already include the change.
    void DoPopulationChange(std::int32_t delta, const GameReligion&);
    void RecomputeFollowers(Id previous, Id responsible, const GameReligion&);
    void OnPlayerGaveInfluenceToken(const GameReligion&);
    static void AddReligiousPressureToList(Id type, Q8 amount, List&);
    static void RemoveOtherReligionsFromList(Id keep, std::int32_t percent, List&);
    void AddReligiousPressure(Id type, Q8 amount, Id responsible, const GameReligion&);
    void RemoveOtherReligions(Id keep, std::int32_t percent);
    void RemovePressureOneReligion(Id type, Q8 amount, Id responsible, const GameReligion&);
    [[nodiscard]] Q8 PressureNeededForMajority(Id type) const;
    void DoReligionFounded(Id type, const GameReligion&);
    void AddOneFollower(Id type, const GameReligion&);
    void SetAllCityToReligion(Id type, const GameReligion&);
    void RecomputeFollowersForList(List&) const;
    void SimulateSpreadReligion(Id type, std::int32_t remove_percent, Q8 amount,
        Id& projected_majority, std::int32_t& followers, const GameReligion&) const;

    void ChangePressureModifier(std::int32_t delta);
    void SetReligionIgnorePressure(bool value);
    [[nodiscard]] bool IsReligionIgnorePressure() const;
    [[nodiscard]] bool HasHolySite() const;
    [[nodiscard]] Q8 GetPressureFromCity(const GameReligion&) const;
    [[nodiscard]] Q8 GetTotalPressureOnCity(Id type, const GameReligion&) const;
    void SetNextReligionDirty();
    void RecomputeNextReligion(const GameReligion&);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Religion
public:
    // XP2 declaration 0x28af250
    GameCore::City::Religion & operator=(const GameCore::City::Religion &);
    // XP2 declaration 0x28bce40  stock constructor
    CityReligion(const GameCore::City::Religion &);
    // XP2 declaration 0x28c2bf0  stock constructor
    CityReligion();
    // XP2 declaration 0x28c2c50
    ~CityReligion();
    // No separate body
    void Copy(GameCore::City::Religion *);
    // No separate body
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x28c2d00  stock game-access
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x28c2d40
    void DoFoundCity();
    // XP2 declaration 0x271fac0
    GameCore::ReligionTypes GetNextReligion() const;
    // XP2 declaration 0x271fad0
    int GetTurnsToNextReligion() const;
    // XP2 declaration 0x2939160  stock game-access
    GameCore::ReligionTypes GetLastRealReligion() const;
    // XP2 declaration 0x28c3ef0
    GameCore::FixedPoint GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const;
    // XP2 declaration 0x28c3fe0
    void GetReligiousPressureBreakdown(GameCore::City::CityReligiousPressureList & vBreakdown) const;
    // No separate body
    int GetPressureModifier() const;
    // XP2 declaration 0x28c4dc0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

} // namespace c6::religion
