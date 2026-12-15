#pragma once

#include "GameCore/Game/Component/IInstance.hpp"
#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/Player/ComponentID.hpp"

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <vector>

namespace GameCore::Definition { struct Project; }

namespace Simulation {
struct TurnUnit;
struct CityPurchase;
struct ProductionDiagnostics;
}

namespace GameCore::Game { struct Archaeology; }
namespace Simulation::World { struct EventChoices; }
namespace GameCore::Combat { struct Results; }
namespace Simulation::CityTransfer { struct World; }
namespace Simulation::Initialization { struct StartingGrants; }
namespace GameCore::City { struct Instance; }
namespace GameCore::Unit { struct Instance; }
namespace GameCore::Player { struct Instance; }
namespace GameCore::Map::Improvement { struct Yields; }
namespace Simulation::PlayerEffects { struct Grants; }
namespace GameCore::Player { struct Stats; }

namespace Simulation {

namespace Heroes {
using Int = std::int32_t;

using Unit = GameCore::Unit::Instance;
using CityRecord = GameCore::City::Instance;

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

}
}

namespace GameCore::Player {

struct HeroClaimData {
    Simulation::Heroes::Int hero, era, turn, last_era;
    HeroClaimData();
    HeroClaimData(Simulation::Heroes::Int type, Simulation::Heroes::Int first, Simulation::Heroes::Int when, Simulation::Heroes::Int last);
    bool operator==(const HeroClaimData&) const = default;

public:
    // XP2 declaration 0x269df60
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace Simulation {

namespace Heroes {

struct Source {
    Int type = 0, value = -1;
    bool operator==(const Source&) const = default;
};

}
}

namespace GameCore::Game { struct HeroesManager; }

namespace Simulation::Heroes {
[[nodiscard]] const GameCore::Game::HeroesManager* ForTraining(const Initialization::StartingGrants*);
}
namespace GameCore::Unit { struct Hero; }

namespace GameCore::Player {

struct Heroes {
    GameCore::Game::HeroesManager& manager;
    Simulation::Heroes::Int id;
    Simulation::PlayerEffects::Grants& grants;
    Stats& stats;
    Instance* m_pkParent = nullptr;
    Simulation::Heroes::Int discovery_project = -1, hut_chance = 0;
    std::vector<bool> discovered{};
    std::vector<Simulation::Heroes::Int> influence_chance{}, suzerain_count{};
    std::vector<Simulation::Heroes::Weight> order{};
    std::vector<HeroClaimData> claims{};
    std::uint64_t archive_id = UINT32_MAX;
    std::vector<std::function<void()>> handles{};

    void Reset();
    [[nodiscard]] bool IsAllowedToUse() const;
    [[nodiscard]] Simulation::Heroes::Int GetCurrentEra() const;
    [[nodiscard]] bool IsHeroDiscovered(Simulation::Heroes::Int hero) const;
    void SetHeroDiscovered(Simulation::Heroes::Int hero, bool value, Simulation::Heroes::Source);
    void RefreshHeroDiscoveryProject();
    [[nodiscard]] bool CanDiscoverHeroes() const;
    [[nodiscard]] Simulation::Heroes::Int GetNextHeroClassDiscovery() const;
    [[nodiscard]] bool CouldClaimHeroNow(Simulation::Heroes::Int hero) const;
    void RebuildHeroDiscoveryOrder();
    void DiscoverHeroOnEncounter(Simulation::Heroes::Int hero);
    Simulation::Heroes::Int GoodyHutAttemptDiscoverHero(bool force);
    Simulation::Heroes::Int NaturalWonderAttemptDiscoverHero(Simulation::Heroes::Int feature, bool force);
    Simulation::Heroes::Int NewContinentAttemptDiscoverHero(Simulation::Heroes::Int continent, bool force);
    void RegisterClaimData(Simulation::Heroes::Int hero);
    [[nodiscard]] Simulation::Heroes::Int GetHeroLastAppearanceEra(Simulation::Heroes::Int hero) const;
    void SetHeroLastAppearanceEra(Simulation::Heroes::Int hero, Simulation::Heroes::Int era);
    [[nodiscard]] Simulation::Heroes::Int GetHeroTotalLifespanMod(Simulation::Heroes::Int hero) const;
    [[nodiscard]] bool IsHeroUnitAlive(Simulation::Heroes::Int hero) const;

public:
    // XP2 declaration 0x265b010
    GameCore::Player::HeroDiscoveryWeightArray GetDiscoveryOrder() const;
    Heroes(GameCore::Game::HeroesManager&, Simulation::Heroes::Int, Simulation::PlayerEffects::Grants&, Stats&);
    ~Heroes();
    void Initialize(Instance& parent);
    void SubscribeToSignals();
    void Uninitialize();
    void UnsubscribeFromSignals();
    // XP2 declaration 0x269c3c0
    String::Basic DiscoveryOrderToString() const;
    // XP2 declaration 0x269cad0
    bool AIAttemptDiscoverHero();
    Simulation::Heroes::Int InfluenceCityStateAttemptDiscoverHero(const Instance* to, bool force);
    // XP2 declaration 0x269d7f0
    bool CanAIClaimHeroNow(GameCore::HeroClassTypes eHeroClassType) const;
    void OnPlayerInitialized(Instance* player);
    void OnPlayerPropertyChanged(const Instance* player, std::uint32_t key, Simulation::Heroes::Int delta);
    void OnCityPropertyChanged(const Simulation::Heroes::CityRecord* city, std::uint32_t key, Simulation::Heroes::Int delta);
    void OnBuildingConstructed(Simulation::Heroes::CityRecord* city, Simulation::Heroes::Int building, Simulation::Heroes::Int, bool);
};

} // namespace GameCore::Player

namespace Simulation {

namespace Heroes {

struct PlayerTotals {
    Int id, discovered = 0, claimed = 0, recalls = 0;
    bool operator==(const PlayerTotals&) const = default;
};
struct HeroTotals {
    Int hero, discoveries = 0, appearances = 0, claimant = -1;
    bool operator==(const HeroTotals&) const = default;
};

}
}

namespace GameCore::Game {

struct HeroesManager final : Component::IInstance {
    const Simulation::Identity::Context& context;
    bool enabled = false, multiplayer = false;
    Simulation::Heroes::Int local = -1, fortify_max = 2;
    std::set<Simulation::Heroes::Int> human{};
    std::map<Simulation::Heroes::Int, Simulation::Heroes::Int> allowances{};
    std::map<Simulation::Heroes::Int, Simulation::Heroes::Definition> classes{};
    std::map<Simulation::Heroes::Int, std::vector<GameCore::City::CulturalIdentity*>> cities{};
    std::function<void(const GameCore::City::CulturalIdentity&, Simulation::Heroes::Int)> report{}; // 0x45b517d6
    // The world owns the map, roster, city components, rules and gameplay RNG.
    Simulation::CityTransfer::World* world = nullptr;
    std::map<Simulation::Heroes::Int, GameCore::Player::Heroes> players{};
    std::vector<Simulation::Heroes::Progression> progression{};
    std::vector<Simulation::Heroes::Int> claimants{};
    std::vector<bool> valid{};
    Simulation::Heroes::Int lost_claim_percent = 0, hut_percent = 0, continent_percent = 0, wonder_percent = 0;
    Simulation::Heroes::Int hero_slot = -1, low_lifespan_threshold = 0;
    std::function<void(Simulation::Heroes::Int turn, std::span<const Simulation::Heroes::PlayerTotals>, std::span<const Simulation::Heroes::HeroTotals>)> track{};
    std::function<void(Simulation::Heroes::Int player, Simulation::Heroes::Int hero)> discovered_signal{};
    std::function<void(Simulation::Heroes::Int player, Simulation::Heroes::Int hero, Simulation::Heroes::Source)> discovered_report{}, discovered_notice{};
    std::function<void(Simulation::Heroes::Unit&, Simulation::Heroes::Int hero)> claimed_notice{}, initialized_signal{}, initialized_report{};
    Archaeology* archaeology = nullptr;
    std::function<void(Simulation::Heroes::CityRecord&, Simulation::Heroes::Int building, Simulation::Heroes::Int hero)> name_override{};
    std::function<void(Simulation::Heroes::CityRecord&, Simulation::Heroes::Int hero, Simulation::Heroes::Int amount)> salvage_notice{};
    // The host supplies any additional decision gate before a discovery or claim.
    std::function<bool(Simulation::Heroes::Int player)> attempt{};
    std::function<bool(Simulation::Heroes::Int player, Simulation::Heroes::Int hero)> claim_allowed{};

    [[nodiscard]] Simulation::Heroes::CityRecord* FindCity(Simulation::Heroes::Int owner, std::uint32_t city) const;
    void Reset(Simulation::Heroes::Int threshold);
    void DoTurn(Simulation::Heroes::Int turn, std::span<const Simulation::Heroes::Int> alive_majors) const;
    void RebuildValidHeroClasses();
    void ValidatePlayerHeroDiscoveryOrders(bool force);
    [[nodiscard]] bool IsHeroClassValid(Simulation::Heroes::Int hero) const;
    [[nodiscard]] Simulation::Heroes::Int GetHeroClaimPlayer(Simulation::Heroes::Int hero) const;
    void SetHeroClaimPlayer(Simulation::Heroes::Int hero, Simulation::Heroes::Int player);
    [[nodiscard]] GameCore::Player::ComponentID GetHeroOriginCityID(Simulation::Heroes::Int hero) const;
    [[nodiscard]] Simulation::Heroes::Int GetUnitHeroClassType(Simulation::Heroes::Int unit) const;
    [[nodiscard]] Simulation::Heroes::Int GetHeroClassUnitType(Simulation::Heroes::Int hero) const;
    [[nodiscard]] Simulation::Heroes::Int GetHeroClassBaseCharges(Simulation::Heroes::Int hero) const;
    void OnUnitTriggerGoodyHut(const Simulation::Heroes::Unit*, Simulation::Heroes::Int hut, const GameCore::Map::Improvement::Yields&);
    [[nodiscard]] Simulation::Heroes::Int GetProjectHeroClass(Simulation::Heroes::Int project) const;
    [[nodiscard]] bool IsHeroProject(Simulation::Heroes::Int project) const;
    [[nodiscard]] bool CanAdvanceProject(const Simulation::Heroes::CityRecord&, Simulation::Heroes::Int project) const;
    [[nodiscard]] bool CanTrain(const Simulation::Heroes::CityRecord&, Simulation::Heroes::Int unit, bool preview, Simulation::ProductionDiagnostics*) const;
    bool CreateHero(Simulation::Heroes::Int player, Simulation::Heroes::Int hero, Simulation::PlotCoord, Simulation::Heroes::Int building);
    void ApplyHeroClassProgression(Simulation::Heroes::Unit*, const Simulation::Heroes::Progression&) const;
    void OnUnitInitialized(Simulation::Heroes::Unit*, Simulation::Heroes::CityRecord*);
    void OnUnitDestroyed(Simulation::Heroes::Unit*);
    void OnUnitPropertyChanged(Simulation::Heroes::Unit*, std::uint32_t key) const;
    void OnCombatOcurred(const GameCore::Combat::Results&) const;
    std::span<const GameCore::Definition::Project> projects{};
    Simulation::Heroes::Int threshold = 0, influence_percent = 10, suzerain_percent = 100;
    std::uint64_t archive_id = UINT32_MAX;
    std::vector<std::function<void()>> handles{};
    bool TryPlaceHeroEpic(const GameCore::Unit::Hero&, Simulation::Heroes::Int work);
    void CreateHeroEpicGreatWork(const GameCore::Unit::Hero&);
    void ConsiderAntiquitySite(Simulation::World::EventChoices&, Simulation::PlotCoord, const GameCore::Map::IInstance::Plot&) const;
    void CreateHeroAntiquitySite(Simulation::Heroes::Int player, Simulation::Heroes::Int hero, Simulation::PlotCoord);
    Simulation::Heroes::Unit* LoadTurnUnit(Simulation::TurnUnit&) const;
    void OnEncounterUnit(Simulation::Heroes::Int player, Simulation::Heroes::Int unit);
    void OnFindWonder(Simulation::Heroes::Int player, Simulation::Heroes::Int feature);
    void OnFindNewContinent(Simulation::Heroes::Int player, Simulation::Heroes::Int continent);
    void OnCityConquered(Simulation::Heroes::CityRecord*);
    void OnCityBuildingOverrideAdded(Simulation::Heroes::CityRecord&, Simulation::Heroes::Int old_type, Simulation::Heroes::Int new_type) const;
    void OnPlayerChangedEra(Simulation::Heroes::Int player);
    void OnTechnologyResearched(GameCore::Player::Heroes*);
    void OnDistrictConstructed(Simulation::Heroes::Int owner);
    void OnGameStarted();
    void InitializePostLoad() override;

    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] bool IsAllowedToUse(Simulation::Heroes::Int player) const;
    [[nodiscard]] Simulation::Heroes::Int CalculateLoyaltyChangePerTurn(const GameCore::City::CulturalIdentity& city,
                                                    Simulation::TurnUnit* unit) const;

public:
    class HeroTrackingData;
    class PlayerHeroesTrackingData;
    static const GameCore::Game::HeroesManager & Get();
    static std::unique_ptr<HeroesManager> CreateComponent(const Simulation::Identity::Context&);
    explicit HeroesManager(const Simulation::Identity::Context&);
    ~HeroesManager() override;
    static HeroesManager* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    void Initialize(GameCore::Game::IInstance*) override;
    void SubscribeToSignals();
    // XP2 declaration 0x2655c50
    void InitializeLogging();
    void Uninitialize() override;
    void UnsubscribeFromSignals();
    const GameCore::Game::IInstance* GetParent() const;
    GameCore::Game::IInstance* EditParent();
    void OnArtifactExtracted(const Simulation::Heroes::Unit*, const GameCore::Map::IInstance::Plot*, Simulation::Heroes::Int work);
    void OnUnitFindWonder(const Simulation::Heroes::Unit* unit, Simulation::Heroes::Int, Simulation::PlotCoord);
    void OnUnitFindNewContinent(const Simulation::Heroes::Unit* unit, Simulation::Heroes::Int);
    void OnCheckNewFaithPurchases(Simulation::Heroes::Int player, Simulation::Heroes::Int new_q8, Simulation::Heroes::Int old_q8);
    // XP2 declaration 0x2657a00
    void LogEvent(GameCore::HeroClassTypes eHeroClass, GameCore::PlayerTypes ePlayer, String::Basic sEvent) const;
    // XP2 declaration 0x2657c60
    void SendHeroClaimedByPlayerNotifications(const GameCore::Player::Instance & kClaimingPlayer, const GameCore::Definition::HeroClass & kHeroInfo, const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2658210
    void SendHeroExpiredNotifications(const GameCore::Unit::Instance & pkHeroUnit, const GameCore::PlotCoord & kLocation, const bool bKilled) const;
    // XP2 declaration 0x2658530
    void OnMetPlayer(GameCore::Player::Instance * pkFirstPlayer, GameCore::Player::Instance * pkSecondPlayer);
    void OnPlayerGaveInfluenceToken(const GameCore::Player::Instance* from, const GameCore::Player::Instance* to, Simulation::Heroes::Int count);
    bool CanResurrectKill(const Simulation::Heroes::Unit* hero, const Simulation::Heroes::Unit* victim) const;
    void ResurrectKill(const Simulation::Heroes::Unit* hero, const Simulation::Heroes::Unit* victim, Simulation::PlotCoord location, Simulation::Heroes::Int damage) const;
    // XP2 declaration 0x2658840
    void SendCanFaithPurchaseHeroNotification(const GameCore::City::Instance & kCity, const GameCore::Definition::HeroClass & kHeroInfo) const;
    // XP2 declaration 0x2658930
    void SendHeroRecalledByPlayerNotifications(const GameCore::Player::Instance & kClaimingPlayer, const GameCore::Definition::HeroClass & kHeroInfo, const GameCore::PlotCoord & kLocation) const;
    bool IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes eUnitType) const;
    bool TryAddHeroArtifactToBuilding(const Simulation::Heroes::Unit* unit);
    struct ClassCommand {
        Simulation::Heroes::Int hero;
        std::uint32_t hash;
        std::optional<bool> passive{};
    };
    std::vector<ClassCommand> commands{};
    const std::uint32_t goody_hut;
    std::map<std::pair<Simulation::Heroes::Int, std::uint32_t>, const Simulation::CityPurchase*> purchases{};
    std::function<void(Simulation::Heroes::Int hero, Simulation::Heroes::Int owner, Simulation::Heroes::Int work)> artifact_log{};
    std::function<void(const Simulation::Heroes::CityRecord&, Simulation::Heroes::Int hero)> faith_notice{};
    [[nodiscard]] bool CanStartCommand(std::uint32_t hash, const Simulation::Heroes::Unit*, std::uint32_t activity) const;
};

} // namespace GameCore::Game

namespace GameCore::Unit {

// The creation and destruction signals use the persistent roster component.
struct Hero {
    Simulation::Heroes::Unit* unit;
    Hero();
    explicit Hero(Simulation::Heroes::Unit* parent);
    Hero(const Hero&);
    ~Hero();
    [[nodiscard]] const Simulation::Heroes::Unit* GetUnit() const;
    Hero& operator=(const Hero&) = delete;
    Simulation::Heroes::Int GetClass() const;
    void Initialize(Simulation::Heroes::Unit&);
    void Reset();
    [[nodiscard]] bool IsHero() const;
    void Set(Simulation::Heroes::Int hero, const GameCore::Game::HeroesManager&);
    [[nodiscard]] GameCore::Player::ComponentID GetOriginCityID() const;
    void SetOriginCityID(GameCore::Player::ComponentID);

    // XP2 declaration 0x2c1bd40
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2c2d5d0
    GameCore::Unit::Hero & Assign(const GameCore::Unit::Hero &);
    // XP2 declaration 0x2c40820
    GameCore::Unit::Hero & Assign(GameCore::Unit::Hero &&);
private:
    // A view borrows the roster. Default construction and native copies own a value.
    struct Value { Simulation::Heroes::Int hero; GameCore::Player::ComponentID origin; };
    std::optional<Value> value{};
};

} // namespace GameCore::Unit

namespace Simulation {

namespace Heroes {

struct Hero {
    TurnUnit* unit;
    const GameCore::Game::HeroesManager& manager;
    [[nodiscard]] Int GetClass() const;
    [[nodiscard]] const Definition* GetClassDefinition() const;
    void DoEndTurn();
};

} // namespace Heroes
} // namespace Simulation

namespace GameCore::Game {

class HeroesManager::HeroTrackingData {
public:
    // XP2 declaration 0x265a680
    HeroTrackingData();
    // XP2 declaration 0x265a700
    ~HeroTrackingData();
private:
    GameCore::HeroClassTypes eClass;  // 0x0
    int iNumDiscoveries;  // 0x4
    int iNumAppearances;  // 0x8
    GameCore::PlayerTypes eClaimPlayer;  // 0xc
};

class HeroesManager::PlayerHeroesTrackingData {
public:
    // XP2 declaration 0x265a630
    PlayerHeroesTrackingData();
    // XP2 declaration 0x265a670
    ~PlayerHeroesTrackingData();
private:
    GameCore::PlayerTypes ePlayer;  // 0x0
    int iNumDiscovered;  // 0x4
    int iNumClaimed;  // 0x8
    int iNumRecalled;  // 0xc
};

} // namespace GameCore::Game
