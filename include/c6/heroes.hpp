#pragma once

#include "c6/identity.hpp"

#include <cstdint>
#include <functional>
#include <map>
#include <set>
#include <vector>

namespace c6 {
struct TurnUnit;
struct NotificationTarget;
struct ProductionDiagnostics;
namespace archaeology { struct World; }
namespace world { struct EventChoices; }
namespace ranged_operations { struct Results; }
namespace city_transfer { struct World; }
namespace found_city { struct Record; }
namespace initialization { struct StartingUnit; }
namespace plot_yield { struct Rules; }
namespace player_effects { struct Grants; }
namespace stats { struct Stats; }

namespace heroes {
using Int = std::int32_t;

using Unit = initialization::StartingUnit;
using CityRecord = found_city::Record;

struct Definition {
    Int radius = 0, loyalty = 0; // Properties 0x11953d5c and 0x86fe4a9d.
    Int unit = -1, project = -1, district = -1;
    std::optional<Int> min_chronology{};
    std::optional<float> min_minor_ratio{}; // 0xab9cc543
    Int epic = -1;
    std::optional<std::uint32_t> artifact_hash{};
};

struct Progression {
    Int hero, era;
    std::optional<Int> melee{}, ranged{}, charges{};
};

struct Weight {
    Int hero, weight;
    bool operator==(const Weight&) const = default;
};

struct Claim {
    Int hero, era, turn, last_era;
    // Linux XP2 RVA 0x269ee50
    Claim() : hero(-1), era(-1), turn(-1), last_era(-1) {}
    Claim(Int type, Int first, Int when, Int last) : hero(type), era(first), turn(when), last_era(last) {}
    bool operator==(const Claim&) const = default;

#if 0 // XP2 scaffold
// GameCore::Player::HeroClaimData
public:
    // XP2 declaration 0x269df60
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct Source {
    Int type = 0, value = -1;
    bool operator==(const Source&) const = default;
};

struct Manager;
struct Player {
    Manager& manager;
    Int id;
    player_effects::Grants& grants;
    const stats::Stats& stats;
    Int discovery_project = -1, hut_chance = 0;
    std::vector<bool> discovered{};
    std::vector<Int> influence_chance{}, suzerain_count{};
    std::vector<Weight> order{};
    std::vector<Claim> claims{};

    void Reset();
    [[nodiscard]] bool IsAllowedToUse() const;
    [[nodiscard]] Int GetCurrentEra() const;
    [[nodiscard]] bool IsHeroDiscovered(Int hero) const;
    void SetHeroDiscovered(Int hero, bool value, Source);
    void RefreshHeroDiscoveryProject();
    [[nodiscard]] bool CanDiscoverHeroes() const;
    [[nodiscard]] Int GetNextHeroClassDiscovery() const;
    [[nodiscard]] bool CouldClaimHeroNow(Int hero) const;
    void RebuildHeroDiscoveryOrder();
    void DiscoverHeroOnEncounter(Int hero);
    Int GoodyHutAttemptDiscoverHero(bool force);
    Int NaturalWonderAttemptDiscoverHero(Int feature, bool force);
    Int NewContinentAttemptDiscoverHero(Int continent, bool force);
    void RegisterClaimData(Int hero);
    [[nodiscard]] Int GetHeroLastAppearanceEra(Int hero) const;
    void SetHeroLastAppearanceEra(Int hero, Int era);
    [[nodiscard]] Int GetHeroTotalLifespanMod(Int hero) const;
    [[nodiscard]] bool IsHeroUnitAlive(Int hero) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::Heroes
public:
    // XP2 declaration 0x269b610
    Player(GameCore::Player::Instance * pkParent);
    // XP2 declaration 0x269b910
    ~Player();
    // XP2 declaration 0x269b9a0
    void Initialize(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x269bdb0
    void Uninitialize();
    // XP2 declaration 0x265b010
    GameCore::Player::HeroDiscoveryWeightArray GetDiscoveryOrder() const;
    // XP2 declaration 0x269c3c0
    String::Basic DiscoveryOrderToString() const;
    // XP2 declaration 0x269cad0
    bool AIAttemptDiscoverHero();
    // XP2 declaration 0x269cf90
    GameCore::HeroClassTypes InfluenceCityStateAttemptDiscoverHero(GameCore::Player::Instance * pkToPlayer, bool bForce);
    // XP2 declaration 0x269d7f0
    bool CanAIClaimHeroNow(GameCore::HeroClassTypes eHeroClassType) const;
private:
    // XP2 declaration 0x269bb90
    void SubscribeToSignals();
    // XP2 declaration 0x269be30
    void UnsubscribeFromSignals();
    // XP2 declaration 0x269da30
    void OnPlayerInitialized(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x269da70
    void OnPlayerPropertyChanged(const GameCore::Player::Instance * pkPlayer, uint uiKey, int iDelta);
    // XP2 declaration 0x269dc40
    void OnCityPropertyChanged(const GameCore::City::Instance * pkCity, uint uiKey, int iDelta);
    // XP2 declaration 0x269de80
    void OnBuildingConstructed(GameCore::City::Instance * pkCity, GameCore::BuildingTypes eBuilding, int iPlotIndex, bool bOriginalConstruction);
#endif // XP2 scaffold
};

struct PlayerTotals {
    Int id, discovered = 0, claimed = 0, recalls = 0;
    bool operator==(const PlayerTotals&) const = default;
};
struct HeroTotals {
    Int hero, discoveries = 0, appearances = 0, claimant = -1;
    bool operator==(const HeroTotals&) const = default;
};

struct Manager {
    const identity::Context& context;
    bool enabled = false, multiplayer = false;
    Int local = -1, fortify_max = 2;
    std::set<Int> human{};
    std::map<Int, Int> allowances{};
    std::map<Int, Definition> classes{};
    std::map<Int, std::vector<identity::CulturalIdentity*>> cities{};
    std::function<void(const identity::CulturalIdentity&, Int)> report{}; // 0x45b517d6
    // The world owns the map, roster, city components, rules and gameplay RNG.
    city_transfer::World* world = nullptr;
    std::map<Int, Player> players{};
    std::vector<Progression> progression{};
    std::vector<Int> claimants{};
    std::vector<bool> valid{};
    Int lost_claim_percent = 0, hut_percent = 0, continent_percent = 0, wonder_percent = 0;
    Int hero_slot = -1, low_lifespan_threshold = 0;
    std::function<void(Int turn, std::span<const PlayerTotals>, std::span<const HeroTotals>)> track{};
    std::function<void(Int player, Int hero)> discovered_signal{};
    std::function<void(Int player, Int hero, Source)> discovered_report{}, discovered_notice{};
    std::function<void(Unit&, Int hero)> claimed_notice{}, initialized_signal{}, initialized_report{};
    archaeology::World* archaeology = nullptr;
    std::function<void(CityRecord&, Int building, Int hero)> name_override{};
    std::function<void(CityRecord&, Int hero, Int amount)> salvage_notice{};
    // The host supplies any additional decision gate before a discovery or claim.
    std::function<bool(Int player)> attempt{};
    std::function<bool(Int player, Int hero)> claim_allowed{};

    [[nodiscard]] CityRecord* FindCity(Int owner, std::uint32_t city) const;
    void Reset(Int threshold);
    void DoTurn(Int turn, std::span<const Int> alive_majors) const;
    void RebuildValidHeroClasses();
    void ValidatePlayerHeroDiscoveryOrders(bool force);
    [[nodiscard]] bool IsHeroClassValid(Int hero) const;
    [[nodiscard]] Int GetHeroClaimPlayer(Int hero) const;
    void SetHeroClaimPlayer(Int hero, Int player);
    [[nodiscard]] NotificationTarget GetHeroOriginCityID(Int hero) const;
    [[nodiscard]] Int GetUnitHeroClassType(Int unit) const;
    [[nodiscard]] Int GetHeroClassUnitType(Int hero) const;
    [[nodiscard]] Int GetHeroClassBaseCharges(Int hero) const;
    void OnUnitTriggerGoodyHut(const Unit*, Int hut, const plot_yield::Rules&);
    [[nodiscard]] Int GetProjectHeroClass(Int project) const;
    [[nodiscard]] bool IsHeroProject(Int project) const;
    [[nodiscard]] bool CanAdvanceProject(const CityRecord&, Int project) const;
    [[nodiscard]] bool CanTrain(const CityRecord&, Int unit, bool preview, ProductionDiagnostics*) const;
    bool CreateHero(Int player, Int hero, PlotCoord, Int building);
    void ApplyHeroClassProgression(Unit*, const Progression&) const;
    void OnUnitInitialized(Unit*, CityRecord*);
    void OnUnitDestroyed(Unit*);
    void OnUnitPropertyChanged(Unit*, std::uint32_t key) const;
    void OnCombatOcurred(const ranged_operations::Results&) const;
    std::function<bool(const Unit&, const Unit&)> can_resurrect{};
    std::function<void(const Unit&, const Unit&, PlotCoord, Int)> resurrect{};
    bool TryPlaceHeroEpic(const Unit*, Int work);
    void CreateHeroEpicGreatWork(const Unit&);
    void ConsiderAntiquitySite(c6::world::EventChoices&, PlotCoord, const Map::Plot&) const;
    void CreateHeroAntiquitySite(Int player, Int hero, PlotCoord);
    Unit* LoadTurnUnit(TurnUnit&) const;
    void OnEncounterUnit(Int player, Int unit);
    void OnFindWonder(Int player, Int feature);
    void OnFindNewContinent(Int player, Int continent);
    void OnCityConquered(CityRecord*);
    void OnCityBuildingOverrideAdded(CityRecord&, Int old_type, Int new_type) const;
    void OnPlayerChangedEra(Int player);
    void OnTechnologyResearched(Player*);
    void OnDistrictConstructed(Int owner);
    void OnGameStarted();
    void InitializePostLoad();

    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] bool IsAllowedToUse(Int player) const;
    [[nodiscard]] Int CalculateLoyaltyChangePerTurn(const identity::CulturalIdentity& city,
                                                    TurnUnit* unit) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::HeroesManager
public:
    // XP2 declaration 0x2654b60
    static const GameCore::Game::HeroesManager & Get();
    // XP2 declaration 0x2654c20
    static GameCore::Game::HeroesManager * CreateComponent();
    // XP2 declaration 0x2654c90
    Manager();
    // XP2 declaration 0x26550c0
    // XP2 declaration 0x26551e0
    virtual ~Manager();  // virtual slot 0
    // No separate body
    Manager(const GameCore::Game::HeroesManager &);
    // No separate body
    GameCore::Game::HeroesManager & operator=(const GameCore::Game::HeroesManager &);
    // XP2 declaration 0x2655220
    virtual void Initialize(GameCore::Game::IInstance * pkParent);  // virtual slot 2
    // XP2 declaration 0x2655da0
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x2656090
    const GameCore::Game::Instance * GetParent() const;
    // XP2 declaration 0x26560a0
    GameCore::Game::Instance * EditParent();
    // XP2 declaration 0x2657a00
    void LogEvent(GameCore::HeroClassTypes eHeroClass, GameCore::PlayerTypes ePlayer, String::Basic sEvent) const;
    // XP2 declaration 0x2658c00
    bool IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes eUnitType) const;
    // XP2 declaration 0x2659750
    bool TryAddHeroArtifactToBuilding(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2659c60
    static bool CanStartCommand(const uint32 uiCommandHash, const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2658660
    static bool CanResurrectKill(const GameCore::Unit::Instance * pkHeroUnit, const GameCore::Unit::Instance * pkVictimUnit);
    // XP2 declaration 0x26586f0
    static void ResurrectKill(const GameCore::Unit::Instance * pkHeroUnit, const GameCore::Unit::Instance * pkVictimUnit, const GameCore::PlotCoord & kLocation, int iPreCombatDamage);
private:
    // XP2 declaration 0x2655360
    void SubscribeToSignals();
    // XP2 declaration 0x2655df0
    void UnsubscribeFromSignals();
    // XP2 declaration 0x2658530
    void OnMetPlayer(GameCore::Player::Instance * pkFirstPlayer, GameCore::Player::Instance * pkSecondPlayer);
    // XP2 declaration 0x26585d0
    void OnPlayerGaveInfluenceToken(GameCore::Player::Instance * pkFromPlayer, GameCore::Player::Instance * pkToPlayer, int iTokensReceived);
    // XP2 declaration 0x2657370
    void OnArtifactExtracted(GameCore::Unit::Instance * pkUnit, GameCore::Map::Plot::Instance * pkPlot, GameCore::GreatWorkTypes eGreatWork);
    // XP2 declaration 0x2657600
    void OnUnitFindWonder(const GameCore::Unit::Instance * pkViewingUnit, GameCore::FeatureTypes eNaturalWonderFeature, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2657720
    void OnUnitFindNewContinent(const GameCore::Unit::Instance * pkViewingUnit, GameCore::ContinentTypes eContinent);
    // XP2 declaration 0x2657840
    void OnCheckNewFaithPurchases(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xNewFaithTotal, GameCore::FixedPoint xOldFaithTotal);
    // XP2 declaration 0x2655c50
    void InitializeLogging();
    // XP2 declaration 0x2657c60
    void SendHeroClaimedByPlayerNotifications(const GameCore::Player::Instance & kClaimingPlayer, const GameCore::Definition::HeroClass & kHeroInfo, const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2658930
    void SendHeroRecalledByPlayerNotifications(const GameCore::Player::Instance & kClaimingPlayer, const GameCore::Definition::HeroClass & kHeroInfo, const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2658210
    void SendHeroExpiredNotifications(const GameCore::Unit::Instance & pkHeroUnit, const GameCore::PlotCoord & kLocation, const bool bKilled) const;
    // XP2 declaration 0x2658840
    void SendCanFaithPurchaseHeroNotification(const GameCore::City::Instance & kCity, const GameCore::Definition::HeroClass & kHeroInfo) const;
#endif // XP2 scaffold
};

// The creation and destruction signals use the persistent roster component.
struct RosterHero {
    Unit* unit;
    void Initialize(Unit&);
    void Reset();
    [[nodiscard]] bool IsHero() const;
    void Set(Int hero, const Manager&);
    [[nodiscard]] NotificationTarget GetOriginCityID() const;
    void SetOriginCityID(NotificationTarget);

#if 0 // XP2 scaffold
// GameCore::Unit::Hero
public:
    // XP2 declaration 0x265af40
    RosterHero(const GameCore::Unit::Hero &);
    // XP2 declaration 0x265afb0
    ~RosterHero();
    // XP2 declaration 0x2c2d5d0
    GameCore::Unit::Hero & operator=(const GameCore::Unit::Hero &);
    // XP2 declaration 0x2c40820
    GameCore::Unit::Hero & operator=(GameCore::Unit::Hero &&);
    // XP2 declaration 0x2c1bbe0
    RosterHero();
    // XP2 declaration 0x265b2c0
    const GameCore::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x2c1bd40
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct Hero {
    TurnUnit* unit;
    const Manager& manager;
    [[nodiscard]] Int GetClass() const;
    [[nodiscard]] const Definition* GetClassDefinition() const;
    void DoEndTurn();
};

} // namespace heroes
} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Game::HeroesManager::HeroTrackingData
namespace GameCore::Game {
struct HeroesManager::HeroTrackingData {
public:
    // XP2 declaration 0x265a680
    HeroTrackingData();
    // XP2 declaration 0x265a700
    ~HeroTrackingData();
    GameCore::HeroClassTypes eClass;  // offset 0x0
    int iNumDiscoveries;  // offset 0x4
    int iNumAppearances;  // offset 0x8
    GameCore::PlayerTypes eClaimPlayer;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::HeroesManager::PlayerHeroesTrackingData
namespace GameCore::Game {
struct HeroesManager::PlayerHeroesTrackingData {
public:
    // XP2 declaration 0x265a630
    PlayerHeroesTrackingData();
    // XP2 declaration 0x265a670
    ~PlayerHeroesTrackingData();
    GameCore::PlayerTypes ePlayer;  // offset 0x0
    int iNumDiscovered;  // offset 0x4
    int iNumClaimed;  // offset 0x8
    int iNumRecalled;  // offset 0xc
};
}
#endif // XP2 scaffold
