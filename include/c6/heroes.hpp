#pragma once

#include "c6/identity/identity.hpp"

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
