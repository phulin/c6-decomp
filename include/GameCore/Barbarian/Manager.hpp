#pragma once

#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Game/Components.hpp"
#include "GameCore/Message/Handle.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace GameCore::AI::BehaviorTree { class Manager; }
namespace GameCore::Game::Capabilities { class Manager; }
namespace GameCore::Game { struct DiplomaticRelations; }
namespace Simulation::AICities { struct ContractOwner; }
namespace Simulation::Initialization { struct StartingGrants; struct GrantPlayer; }
namespace GameCore::Unit { struct Instance; }

namespace Simulation::DistrictConstruction { struct World; }

namespace Simulation {

struct TurnUnit;
}

namespace GameCore::Barbarian { struct Manager; }
namespace GameCore::AI { class AiTarget; }

namespace Simulation {
struct ClanReports;
struct TribeLifecycle;
struct TribeConversion;
}

namespace GameCore::Map::Improvement { struct Builder; }
namespace GameCore::Unit { struct Manager; }
namespace GameCore::FreeCities { struct Manager; }
namespace GameCore::Configuration::Player { struct Instance; }
namespace GameCore::Map { class UnitContainer; }
namespace GameCore::Barbarian { struct ClansManager; }

namespace Simulation {

// Borrowed game services. Subscribe binds the indicated receiver method and
// returns its disconnect operation. Keep receivers stable while subscribed.
struct NpcGame {
    enum class Signal {
        city_transferred, improvement_pillaged, building_pillaged, district_pillaged,
        combat, location, tree_notice, game_started, improvement_created,
        improvement_destroyed, city_spotted, pillage, turn_activate,
        tribe_created, tribe_destroyed, tech_stolen, unique_unit_claimed, converted,
        raided, hired, bribed, bribe_expired, ransomed, incited, turn_ended, city_built
    };
    using Receiver = std::variant<GameCore::Barbarian::Manager*, GameCore::FreeCities::Manager*, GameCore::Barbarian::ClansManager*>;
    using Handle = std::function<void()>;
    std::function<Handle(Signal, Receiver)> subscribe{};
    const GameCore::Map::UnitContainer* occupants = nullptr;
    TribeConversion* conversion = nullptr;
    bool signals_available = true;
};

struct NpcUnit {
    std::uint32_t controller = 0xffffffff;
    std::int32_t tribe = -1, build_charges = 0, ai_type = -1;
    PlotCoord location{-9999, -9999};
    // Optional live record, owned by the player's unit roster.
    GameCore::Unit::Instance* record = nullptr;
    [[nodiscard]] std::int32_t GetAIType() const;
    void SetAIType(std::int32_t);
    void SetBarbarianTribeIndex(std::int32_t);
};

}

namespace GameCore::AI::Control {

struct Instance {
    std::uint32_t id;
    bool has_callbacks = true, destroy = false;
    GameCore::AI::Control::Callbacks* callbacks = nullptr;
    GameCore::AI::Control::ControlPriority run_priority{1}, recruit_priority{1};
    [[nodiscard]] std::uint32_t GetID() const noexcept;
    [[nodiscard]] bool IsValid() const noexcept;
    [[nodiscard]] bool ShouldDestroy() const noexcept;
    void MarkForDestroy() noexcept;

public:
    GameCore::AI::Control::Callbacks & GetCallbacks() const;
    // XP2 declaration 0x201ce00
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x201ce70
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x201cee0
    static void Construct();
    // XP2 declaration 0x201cf10
    void Destruct();
    bool Initialize(unsigned id, GameCore::AI::Control::Callbacks * functionoid);
    GameCore::AI::Control::ControlPriority GetRecruitPriority() const;
    void SetRunPriority(GameCore::AI::Control::ControlPriority priority);
};

} // namespace GameCore::AI::Control

namespace Simulation {

class TurnEffects;

enum class OffTurnStatus : std::int32_t { idle, more, stop };

}

namespace GameCore::AI::Control {

struct Manager {
    using CheckTime = std::function<Simulation::OffTurnStatus()>;
    using OffTurnListener = std::function<Simulation::OffTurnStatus(CheckTime)>;
    using Listener = std::function<void(std::int32_t, bool, GameCore::Random&)>;
    enum class Step { start_timer, lock, process_ai, wait, unlock, report, end_processing };
    std::int32_t player = -1, priority = 4;
    bool human = false, running_as_human = false, has_out_of_turn_processing = false;
    std::vector<Simulation::NpcUnit*> units{};
    std::vector<Instance> controllers{};
    std::uint32_t removing = 0xffffffff;
    bool suppress_off_turn = false;
    bool initialized = false;
    FAutoArchiveClassContainer<Manager> m_syncArchive{*this, "AI::Control::Manager"};
    std::uint32_t next_controller_id = 0;
    std::function<bool(std::int32_t)> begin_signal{};
    std::vector<std::function<bool(std::int32_t)>> update{};
    std::vector<std::function<void(std::int32_t)>> finish{};
    Simulation::TurnEffects* timing = nullptr;
    std::function<double()> elapsed_seconds{};
    std::vector<std::variant<GameCore::Barbarian::Manager*, GameCore::FreeCities::Manager*, Listener>> listeners{};
    std::function<void(Step)> run{};
    std::function<bool()> off_turn_signal{};
    std::vector<std::function<bool(std::int32_t)>> begin{};
    std::vector<OffTurnListener> off_turn{};
    CheckTime check_time{};
    // A registration may outlive its control. Both remain at stable addresses.
    std::shared_ptr<void> signal_lifetime = std::make_shared<int>();
    [[nodiscard]] bool DispatchOffTurn(bool activating = false);
    [[nodiscard]] bool Find(std::uint32_t id);
    [[nodiscard]] bool Find(std::uint32_t id) const;
    [[nodiscard]] std::int32_t GetPlayer() const noexcept;
    [[nodiscard]] bool HasOutOfTurnProcessing() const noexcept;
    [[nodiscard]] bool IsDoneTurn() const noexcept;
    void DestroyController(std::uint32_t id);
    void DestroyController(Instance& controller);
    void FreeUnits(std::uint32_t id);
    void GetMyUnits(std::uint32_t controller, std::vector<std::uint32_t>& result) const;
    void BeginTurn();
    void DoTurn(bool active, GameCore::Random& gameplay);
    void DoTurnDeactivate(bool final);
    void DoTurnActivate(bool first, GameCore::Random& gameplay);

public:
    GameCore::Player::Instance* owner{};
    std::vector<std::shared_ptr<Simulation::AICities::ContractOwner>> contracts{};
    std::weak_ptr<Simulation::Initialization::PlayerStorage> players;
    GameCore::Message::Handle m_unitCreatedHandle; // 0x190
    Manager() = default;
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    ~Manager();
    void clearContracts();
    bool IsInitialized() const;
    // XP2 declaration 0x201cf80
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x201d0c0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x201d2b0
    static void Construct();
    // XP2 declaration 0x201d690
    void Destruct();
    void Uninitialize();
    void Initialize(GameCore::Player::Instance * player);
    void InitArchive();
    void OnUnitCreated(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x201dd70
    void OnPlayerConnectionChange(GameCore::PlayerTypes player);
    // XP2 declaration 0x201dde0
    void InitializePostLoad();
    GameCore::AI::Control::Instance * CreateController(GameCore::AI::Control::Callbacks * functionoid);
    void SubmitContract(GameCore::AI::Control::Handle & contract);
    void DirectlyAddContract(GameCore::AI::Control::Contract * contract);

    void RemoveContract(unsigned id);

    GameCore::AI::Control::Contract * FindContract(unsigned id);

    bool CheckContract(unsigned id) const;

    void GetMyCities(unsigned id, GameCore::IdList & cityList) const;
    void RecruitUnits(const GameCore::Player::Instance& owner, Simulation::Initialization::StartingGrants& grants,
                      GameCore::AI::Control::ControlPriority priority, std::uint32_t id,
                      GameCore::AI::Control::UnitEvaluator* evaluator, int value, bool overrideLocks) const;
    Simulation::NpcUnit* findUnit(std::uint32_t id) const;

    // Stable storage for starting units and replacements outside the NPC spawn adapter.
    std::map<std::uint32_t, Simulation::NpcUnit> upgradeViews{};
    Simulation::NpcUnit& trackUpgrade(GameCore::Unit::Instance& unit);
    void retireUnit(GameCore::Unit::Instance& unit);
    void AssignCity(GameCore::IDType cityId, GameCore::IDType controlId) const;
};

} // namespace GameCore::AI::Control

namespace Simulation {

struct NpcUnitDefinition {
    std::string name;
    std::vector<std::string> tags;
    std::int32_t combat, domain = 1;
    bool can_ever_train = true, major_only = false;
    std::int32_t tech = -1, civic = -1;
    bool enabled_by_religion = false;
    std::int32_t religious_strength = 0, formation_class = 0, build_charges = 0;
    bool has_trait = false;
    std::vector<std::int32_t> replaces{};
    std::int32_t ranged_combat = 0, base_moves = 0;
    bool clan_excluded = false; // Unit property 0x850b3362
    std::int32_t bombard = 0;
    std::optional<std::uint32_t> trait_hash{};
};

struct TreeTarget {
    std::int32_t component_owner = -1;
    std::optional<std::int32_t> city_owner{};
};

// The host owns units and maintains live occupancy and roster order through
// creation, placement and destruction. Both NPCs read the ordinary yield map.
struct NpcPlayer {
    std::int32_t id;
    GameCore::Map::Improvement::Yields& world;
    const std::vector<NpcUnitDefinition>& definitions;
    std::vector<NpcUnit*> units{};
    std::function<bool(std::uint32_t)> tree_exists{};
    std::function<bool(std::int32_t plot)> occupied{};
    std::function<NpcUnit*(std::int32_t type, PlotCoord)> create{};
    std::function<void(NpcUnit&, bool, std::int32_t)> destroy{};
    std::function<bool(NpcUnit&, PlotCoord, std::uint32_t, PlotCoord&, std::uint32_t)> valid{};
    std::function<void(NpcUnit&, PlotCoord, std::uint32_t, std::uint32_t)> place{};
    std::function<void(NpcUnit&)> unit_initialized{};
    std::function<void(std::uint32_t, std::uint32_t)> destroy_tree{};
    std::function<std::optional<TreeTarget>(std::uint32_t)> tree_target{};
    std::function<void(std::uint32_t)> remove_tree{};
    bool initialized = true;
    // The actor's tree manager must outlive these bindings.
    void BindTrees(GameCore::AI::BehaviorTree::Manager&);
    GameCore::Player::Instance* live = nullptr;
    // Keep one stable view per allocated unit until the host completes delayed cleanup.
    void BindUnits(GameCore::Unit::Manager&, std::map<std::uint32_t, NpcUnit>& views);
};

struct NpcKnowledge {
    const GameCore::Game::Techs& technologies;
    const GameCore::Game::Culture& civics;
    GameCore::Player::Techs& techs;
    GameCore::Player::Culture& culture;
    Research::ResearchEffects effects{};
    std::vector<bool> free_techs{}, free_civics{};
    std::int32_t tech_percent = 0;
};

struct NpcMajor {
    std::int32_t id;
    const GameCore::Player::Techs& techs;
    const GameCore::Player::Culture& culture;
    bool human = false;
    std::int32_t handicap = -1;
    std::function<bool(PlotCoord)> revealed{};
};

struct CampPlot {
    std::int32_t region = -1, area_size = -1;
    bool visible = false, visible_to_major = false, can_have_camp = false;
    bool coastal_land = false, lake = false;
};

}

namespace GameCore::Barbarian {

struct CampLocation {
    CampLocation();
    explicit CampLocation(std::int32_t value) : index(value) {}
    [[nodiscard]] std::int32_t GetPlotIndex() const;
    void SetPlotIndex(std::int32_t);
    bool operator==(const CampLocation&) const = default;
private:
    std::int32_t index;

public:
    // XP2 declaration 0x2833270
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x28337f0
    GameCore::Barbarian::CampLocation & Assign(const GameCore::Barbarian::CampLocation & rhs);
    // XP2 declaration 0x2839610
    GameCore::Barbarian::CampLocation & Assign(GameCore::Barbarian::CampLocation && rhs);
};

struct CampLocationEvaluation {
    CampLocationEvaluation();
    CampLocationEvaluation(std::int32_t plot, std::int32_t score) : index(plot), score_q8(score) {}
    static bool LowerScore(const CampLocationEvaluation&, const CampLocationEvaluation&);
    std::int32_t index = -1, score_q8 = -256;
    [[nodiscard]] bool operator<(const CampLocationEvaluation& other) const;

public:
    // XP2 declaration 0x2831f50
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x283cc80
    static void Construct(GameCore::Barbarian::CampLocationEvaluation &&);
    // XP2 declaration 0x283ce40
    GameCore::Barbarian::CampLocationEvaluation & Assign(const GameCore::Barbarian::CampLocationEvaluation &);
    // XP2 declaration 0x283d590
    GameCore::Barbarian::CampLocationEvaluation & Assign(GameCore::Barbarian::CampLocationEvaluation &&);
};

} // namespace GameCore::Barbarian

namespace Simulation {

struct CampRegion {
    std::int32_t id;
    std::vector<GameCore::Barbarian::CampLocationEvaluation> sites;
    bool has_location = false, complete = false;
    void Execute(const GameCore::Barbarian::Manager& manager);

};

struct TribeType {
    std::vector<std::int32_t> names{};
    bool coastal = false;
    std::int32_t resource = -1, resource_range = 0;
    std::int32_t spawn_interval = 15, ranged_percent = 25;
    std::int32_t raid_boldness = 0, attack_boldness = 0;
    std::string defender{}, scout{}, melee{}, ranged{}, siege{}, support{};
    std::vector<std::pair<std::string, std::int32_t>> bonus{};
    std::uint32_t raid_operation = 0, attack_operation = 0;
    std::int32_t bribe_cost = 0, incite_cost = 0, raid_interval = 0, raid_points = 0;
    std::int32_t hire_interval = 0, bribe_interval = 0, incite_interval = 0;
    std::int32_t hire_points = 0, bribe_points = 0, incite_points = 0, ransom_points = 0;
    std::string scouting_request{};
    std::vector<GameCore::Definition::BarbarianAttackForceReference> attacks{};
};

struct TribeName {
    std::int32_t type;
    std::optional<std::int32_t> scouts{}, military{}, interval{}, ranged_percent{}, raid_boldness{};
    std::optional<std::uint32_t> raid_operation{};
    std::optional<std::string> scouting_request{};
    std::vector<GameCore::Definition::BarbarianAttackForceReference> attacks{};
};

struct TribeCity {
    std::int32_t owner;
    std::uint32_t id;
};

struct TribeTarget {
    PlotCoord location;
    std::int32_t owner, handicap;
};

struct TribeOperation {
    PlotCoord target{-9999, -9999}, rally{-9999, -9999};
    std::int32_t enemy = -1;
    std::uint32_t tree = 0xffffffff;
};

struct ClanPlayerStats {
    // Raid, hire, bribe, incite and ransom, in that order.
    std::array<std::int32_t, 5> counts, last_turns;
    std::vector<std::int32_t> hired{};
    ClanPlayerStats();
    void AddHiredUnit(std::int32_t type);

    public:
        // XP2 declaration 0x2829cf0
        // DWARF: AutoVariableString toString() const;
        AutoVariableString toString() const;
        // XP2 declaration 0x282a970
        void Destruct();
        // XP2 declaration 0x282a9f0
        ClanPlayerStats & Assign(const ClanPlayerStats &);
        // XP2 declaration 0x282ad90
        static void Construct(const ClanPlayerStats &);
        // XP2 declaration 0x282b140
        static void Construct(ClanPlayerStats &&);
        // XP2 declaration 0x282b510
        ClanPlayerStats & Assign(ClanPlayerStats &&);
    };

using InciteTargets = std::vector<std::pair<std::int32_t, std::int32_t>>;
bool HigherInciteWeight(const InciteTargets::value_type&, const InciteTargets::value_type&);
void StableSortItems(InciteTargets&);

struct ClanProperties {
    std::optional<std::int32_t> last_raid{}, last_bribe{}; // 0x2e7b14d7, 0x0e6087ac
    std::optional<std::int32_t> last_hire{}, last_incite{}; // 0x5e92bc93, 0x7aecdbb9
    std::optional<std::int32_t> inciter{}, incited_against{}; // 0x7597d9a4, 0x0b1365e2
};

}

namespace GameCore::Barbarian {

struct Instance : Simulation::ClanProperties {
    Instance(const Instance&) = default;
    Instance& operator=(const Instance&) = default;
    Instance(Instance&&);
    Instance& operator=(Instance&&) = default;
    Instance();
    std::int32_t index = -1, name = -1;
    Simulation::PlotCoord camp{-9999, -9999};
    bool alive = false;
    std::int32_t rampage_target = -1, turns_in_enemy_territory = 0;
    std::int32_t boldness = 0, max_scouts = 1, scouts = 0, turns_since_scout_death = 0;
    std::int32_t max_military = 5, military = 0;
    std::uint32_t scouting_tree = 0xffffffff, raiding_tree = 0xffffffff, attack_tree = 0xffffffff;
    std::vector<Simulation::TribeCity> scouted{}, raided{};
    std::int32_t raid_score = 0, turns_since_spawn = 0, percent_ranged = 25, interval = 15;
    std::vector<std::string> needed{};
    std::int32_t melee = 0, ranged = 0, siege = 0, support = 0;
    std::vector<std::int32_t> clan_techs{}, bribes{};
    std::vector<Simulation::ClanPlayerStats> stats{};
    Simulation::InciteTargets incite_targets{};
    std::int32_t steal_cooldown = -1, conversion = 0, local_food = 0;
    [[nodiscard]] const Simulation::ClanProperties& GetDynamicProperties() const;
    Simulation::ClanProperties& EditDynamicProperties();
    [[nodiscard]] std::int32_t GetLocalFoodYield() const;
    [[nodiscard]] std::int32_t GetRaidScore() const;
    [[nodiscard]] std::int32_t GetRampageTarget() const;
    [[nodiscard]] bool HasUnit(const Manager&, std::string_view tag) const;
    void SetRequiredSpawn(const std::vector<std::string>&);
    void InitializeSignals();
    void OnCitySpotted(Manager&, const Simulation::NpcUnit&, const Simulation::PlotYield::CityState*);
    void OnBehaviorTreeNotice(Manager&, std::uint32_t);
    void VisitUnitSite(Simulation::NpcPlayer&, const GameCore::Map::IInstance::Plot&, std::int32_t type, std::int32_t count,
                       std::vector<Simulation::NpcUnit*>& created);
    void VisitFoodPlot(const GameCore::Map::Improvement::Yields&, const GameCore::Map::IInstance::Plot*);
    [[nodiscard]] bool IsAlive() const;
    void SetAlive(bool);
    [[nodiscard]] std::int32_t GetTribeNameType() const;
    void OnUnitDied(const Manager&, const GameCore::Unit::Instance&);
    void ExpelForeignUnitsFromCamp(Simulation::TribeLifecycle&);
    void ExpelTribeUnitsFromPlayerTerritory(Simulation::TribeLifecycle&, std::int32_t player);
    void SetRampageTarget(std::int32_t player);
    [[nodiscard]] GameCore::Unit::Instance* FindFirstRansomUnit(
        Simulation::Initialization::GrantPlayer& barbarians, std::int32_t player) const;
    void Reset(Simulation::NpcPlayer&);
    void Uninitialize(Simulation::NpcPlayer&);
    void Initialize(Manager&, std::int32_t id, std::int32_t tribe_name, Simulation::PlotCoord location);
    void SetWarriorSpawnRate(const Manager&, std::int32_t turns);
    void RecalculateLocalFoodYield(const GameCore::Map::Improvement::Yields& world);
    [[nodiscard]] bool IsConversionEnabled() const;
    [[nodiscard]] bool HasClanTech(std::int32_t tech) const;
    void SetHasClanTech(std::int32_t tech, bool value);
    void StealTech(Manager&, std::int32_t tech);
    [[nodiscard]] std::int32_t FindBestAvailableUnit(const Manager&, std::string_view tag) const;
    std::vector<Simulation::NpcUnit*> CreateUnits(Manager&, std::string_view tag, Simulation::PlotCoord center,
                                      std::int32_t radius, std::int32_t count, bool exact = false);
    bool CreateDefender(Manager&, Simulation::PlotCoord);
    bool CreateScouts(Manager&, Simulation::PlotCoord, std::int32_t radius, std::int32_t count);
    bool CreateBonusUnits(Manager&, Simulation::PlotCoord, std::int32_t radius);
    bool CreateMeleeUnit(Manager&, Simulation::PlotCoord, std::int32_t radius);
    bool CreateRangedUnit(Manager&, Simulation::PlotCoord, std::int32_t radius);
    bool CreateSiegeUnit(Manager&, Simulation::PlotCoord, std::int32_t radius);
    bool CreateSupportUnit(Manager&, Simulation::PlotCoord, std::int32_t radius);
    [[nodiscard]] std::int32_t GetTribeType(const Manager&) const;
    [[nodiscard]] std::int32_t GetTribeIndex() const;
    [[nodiscard]] const Simulation::ClanPlayerStats& GetStats(std::int32_t player) const;
    Simulation::ClanPlayerStats& EditStats(std::int32_t player);
    [[nodiscard]] const Simulation::TribeName* GetTribeNameReference(const Manager&) const;
    [[nodiscard]] std::int32_t GetConversionPoints() const;
    [[nodiscard]] std::int32_t GetConversionPercent(const Simulation::TribeConversion&) const;
    void SetConversionEnabled(Simulation::TribeConversion&, bool);
    void SetConversionPoints(Manager&, std::int32_t value);
    void ChangeConversionPoints(Manager&, std::int32_t delta);
    [[nodiscard]] std::int32_t GetRaidingTarget(const Simulation::NpcPlayer&) const;
    [[nodiscard]] std::int32_t GetAttackTarget(const Simulation::NpcPlayer&) const;
    void SetPlayerBribeTurnsRemaining(Simulation::NpcPlayer&, std::int32_t player, std::int32_t turns);
    void ChangePlayerBribeTurnsRemaining(Simulation::NpcPlayer&, std::int32_t player, std::int32_t delta);
    [[nodiscard]] std::int32_t GetPlayerBribeTurnsRemaining(std::int32_t player) const;
    [[nodiscard]] Simulation::PlotCoord GetCampLocation() const;
    [[nodiscard]] Simulation::InciteTargets GetInciteTargets() const;
    void AddInciteTarget(std::int32_t player);
    [[nodiscard]] Simulation::InciteTargets GetAvailableInciteTargetsForPlayer(
        std::int32_t player, const GameCore::Game::DiplomaticRelations&) const;
    [[nodiscard]] std::int32_t SelectInciteTarget(std::int32_t player, const GameCore::Game::DiplomaticRelations&) const;
    void ResetRaidScore();
    bool StartRaidingBehaviorTree(Manager&, const Simulation::TribeTarget&);
    bool StartCityAttackBehaviorTree(Manager&, const Simulation::TribeTarget&);
    void OnTurnActivate(Manager&, GameCore::Random&);

public:
    // XP2 declaration 0x2825470
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    void AdjustForceNeeded(const Manager& manager, unsigned int & numMelee, unsigned int & numRanged, unsigned int & numSiege, unsigned int & numSupport, GameCore::HandicapTypes handicap, bool raidingForce) const;
    const GameCore::Definition::BarbarianAttackForce * GetAttackForceForTribe(const Manager& manager, GameCore::HandicapTypes targetHandicap, bool raidingForce) const;
    // DWARF: const GameCore::City::Instance * GetNearestPlayerCity(int iMaxDistance, GameCore::PlayerTypes eOwner) const;
    const GameCore::City::Instance* GetNearestPlayerCity(int iMaxDistance, GameCore::PlayerTypes eOwner,
                                                        const Simulation::DistrictConstruction::World& sites) const;
    // XP2 declaration 0x2838390
    void Destruct();
};

} // namespace GameCore::Barbarian

namespace Simulation {

struct UniqueUnitClaim {
    std::int32_t unit = -1, tribe = -1, turn = -1;
};

}

namespace GameCore::Barbarian {

struct ClansManager {
    static bool IsActive(const GameCore::Game::Capabilities::Manager&);
    static void OnViewForeignUnit(Manager&, bool active, const Simulation::TurnUnit*, const GameCore::Map::IInstance::Plot*,
                                  const Simulation::Initialization::StartingGrants&);
    static void OnForeignUnitMovedNearCamp(Manager&, bool active, const Simulation::TurnUnit*, const GameCore::Map::IInstance::Plot*);
    ClansManager();
    ClansManager(std::int32_t chance, std::int32_t turns, std::int32_t spread);
    ~ClansManager();
    std::int32_t increment_chance = 0, interval = 0, variance = 0;
    std::function<bool(const Instance&, std::int32_t unit)> can_train{};
    std::function<void(Instance&, std::int32_t)> expired{};
    std::function<void(bool)> activate{};
    std::function<void()> game_started{};
    std::function<void(Instance&, std::int32_t)> conversion_changed{}, raided{}, bribed{};
    Simulation::ClanReports* reports = nullptr;
    [[nodiscard]] std::int32_t GetUniqueUnitClaimTribe(std::int32_t type) const;
    [[nodiscard]] std::int32_t SelectBestTribeHireUnit(const Manager&, const Instance&) const;
    std::function<void(Instance&, std::int32_t, std::int32_t)> hired{}, incited{};
    std::function<void(Instance&, GameCore::Unit::Instance&, std::int32_t)> ransomed{};
    std::function<void(std::int32_t tribe)> destroyed_log{};
    std::array<Simulation::NpcGame::Handle, 13> handles{};
    Manager* manager = nullptr;
    std::vector<Simulation::UniqueUnitClaim> unique_claims{};
    Simulation::TribeLifecycle* lifecycle = nullptr;
    void Initialize(Manager&);
    void SubscribeToSignals();
    void UnsubscribeFromSignals();
    void Uninitialize();
    void OnTribeDestroyed(const Instance*);
    [[nodiscard]] bool IsClanExcludeUnitType(const Simulation::NpcPlayer&, std::int32_t type) const;

public:
    // XP2 declaration 0x26376a0
    void InitializeLogging();
    // XP2 declaration 0x2638560
    void LogStats();
    [[nodiscard]] std::int32_t SelectTribeTypeForPlot(const GameCore::Map::IInstance::Plot*, GameCore::Random&) const;
    [[nodiscard]] std::int32_t GetTribePriorityForPlot(std::int32_t type, const GameCore::Map::IInstance::Plot*) const;
    static bool TestBarbarianTribeMapCondition(const GameCore::Definition::BarbarianTribe_MapConditionSet*,
                                               const GameCore::Map::IInstance::Plot*, const GameCore::Map::Improvement::Yields&);
    [[nodiscard]] std::int32_t GetBestTechStealForTribe(Instance*, GameCore::Random&) const;
    void OnTribeStoleTech(Instance*, std::int32_t tech);
    void OnTribeClaimedUniqueUnit(Instance*, std::int32_t unit);
    void OnTribeConvertedToCiv(Instance*, std::int32_t player);
    void OnGameTurnEnded(std::uint32_t turn);
    // XP2 declaration 0x263c5c0
    void LogEvent(int iTribeIndex, String::Basic sEvent);
    // XP2 declaration 0x263c7a0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x283b160
    GameCore::Barbarian::ClansManager & Assign(GameCore::Barbarian::ClansManager &&);
};

struct Manager : Simulation::Components::Component {
    using Simulation::Components::Component::InitializePlayer;
    Manager();
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, Simulation::Components::Factory);
    static std::unique_ptr<Manager> CreateComponent();
    void InitializePostLoad() override;
    [[nodiscard]] const std::vector<Instance>& GetTribes() const;
    std::vector<Instance>& EditTribes();
    [[nodiscard]] const ClansManager* GetClansManager() const;
    ClansManager* EditClansManager();
    [[nodiscard]] std::int32_t GetTribeType(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetRaidScoreForTribe(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetRampageTarget(std::int32_t index) const;
    [[nodiscard]] bool IsDefender(std::int32_t type) const;
    void GetRampagingTribes(std::vector<std::int32_t>&) const;
    void IncrementTurnsInTerritory(std::int32_t index, bool reset);
    void ChangeSpawnRate(std::int32_t index, std::int32_t turns);
    void SetNeededSpawns(std::int32_t index, const std::vector<std::string>& tags);
    std::int32_t CreateTribeOfType(std::int32_t type, std::int32_t plot, GameCore::Random&);
    std::int32_t CreateSpecificTribe(std::int32_t name, std::int32_t plot);
    bool CreateTribeUnits(std::int32_t index, std::string_view tag, std::int32_t count,
                          std::int32_t plot, std::int32_t radius);
    bool StartOperationWithCityTarget(std::int32_t index, const char* operation,
                                      std::int32_t owner, std::uint32_t city_id);
    GameCore::AI::GlobalAi* global_ai = nullptr;
    GameCore::Map::Improvement::Builder* build = nullptr;
    void BindCamps(GameCore::Map::Improvement::Builder&);
    void UnitSawPlot(const GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot&);
    Simulation::NpcPlayer* player = nullptr;
    Simulation::NpcKnowledge* knowledge = nullptr;
    std::int32_t control_priority = 4, current_turn = 0, boldness_per_turn = 0;
    Simulation::Economic economic{100};
    ClansManager* clans = nullptr;
    std::vector<Simulation::NpcMajor> alive_majors{};
    std::vector<Simulation::TribeType> types{};
    std::vector<Simulation::TribeName> names{};
    std::vector<Instance> tribes{};
    std::vector<Simulation::CampPlot> plots{};
    std::vector<Simulation::CampRegion> regions{};
    std::vector<CampLocation> previous_camps{};
    std::uint32_t desired_camps = 0, num_camps = 0, total_camps_placed = 0;
    std::int32_t improvement = -1, first_percent = 0, min_city = 0, min_camp = 0, extra_distance = 0;
    bool ignore_improvement = false, create_initial_units = true;

    // Set the improvement and return whether the creation signal fires.
    std::function<bool(std::int32_t plot, std::int32_t improvement, std::int32_t owner)> set_improvement{};
    std::function<void(std::int32_t player, Simulation::PlotCoord)> notify{};
    std::function<void(Instance&)> tribe_created{};
    std::function<std::optional<Simulation::TribeTarget>(Simulation::TribeCity)> city{};
    std::function<Simulation::TribeOperation*(std::uint32_t operation, Simulation::PlotCoord, bool)> start{};
    std::function<std::uint32_t(std::uint32_t tree, const Instance&, const Simulation::TribeTarget&)> assign{};
    std::function<void(bool attack, std::int32_t name, const Simulation::TribeTarget&)> operation_started{};

    std::vector<std::int32_t> allowed_raid_turn{};
    std::function<void(Instance&)> tribe_destroyed{};
    std::int32_t boldness_per_scout_lost = 0, boldness_per_unit_lost = 0, boldness_per_kill = 0;
    Simulation::NpcGame* game = nullptr;
    std::uint64_t archive_id = 0xffffffff;
    std::vector<std::int32_t> defender_types{};
    std::array<Simulation::NpcGame::Handle, 9> handles{};
    void Initialize(Simulation::NpcGame&);
    void InitializeSignals();
    void Reset();
    void Uninitialize() override;
    // Optional whole-listener overrides for hosts with existing signal wiring.
    std::function<void(Instance&, std::uint32_t)> tree_notice{};
    GameCore::AI::Control::Manager* control = nullptr;
    std::function<const Simulation::PlotYield::CityState*(std::uint32_t)> notice_city{};
    // Stable views of the camp plots used by live scouting triggers.
    std::span<const GameCore::Map::Plot::Instance> campPlots{};
    std::function<void(std::int32_t name, const Simulation::PlotYield::CityState&)> spotted_signal{};
    std::function<void(std::uint32_t, Simulation::WorkerCityID, const GameCore::Unit::Instance&)> spotted_report{};
    std::int32_t max_throttle_per_raid = 0, lower_throttle_per_difficulty = 0;
    std::function<std::int32_t(std::int32_t owner)> handicap{};
    std::function<void(Instance&, const Simulation::NpcUnit&, const Simulation::PlotYield::CityState*)> city_spotted{};
    void OnCitySpotted(const Simulation::NpcUnit&, const GameCore::Map::IInstance::Plot&);
    void OnBehaviorTreeNotice(std::uint32_t tree, std::int32_t index);
    [[nodiscard]] const Instance* GetRaidingTribe(std::int32_t target) const;
    [[nodiscard]] const Instance* GetAttackingTribe(std::int32_t target) const;
    [[nodiscard]] Simulation::PlotCoord GetCampForTribe(std::int32_t owner, std::int32_t index) const;
    void OnCombatOccurred(const GameCore::Unit::Instance* attacker, const GameCore::Unit::Instance* defender);
    void OnPillage(const GameCore::Unit::Instance*, std::int32_t improvement, std::int32_t building,
                   std::int32_t district, std::int32_t plot);
    void OnImprovementDestroyed(const GameCore::Unit::Manager&, const GameCore::Map::IInstance::Plot&, std::int32_t owner,
                                std::int32_t type, bool pillaged);
    void RemoveTribe(GameCore::Map::Improvement::Builder&, std::int32_t index);
    [[nodiscard]] Simulation::NpcPlayer* GetPlayer() const;
    [[nodiscard]] bool IsPlotBarbarianCamp(const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] const Instance* GetTribe(std::int32_t index) const;
    Instance* EditTribe(std::int32_t index);
    Instance* GetTribe(std::int32_t index);
    [[nodiscard]] const Instance* GetTribeByCampLocation(Simulation::PlotCoord) const;
    Instance* EditTribeByCampLocation(Simulation::PlotCoord);
    Instance* GetTribeByCampLocation(Simulation::PlotCoord);
    void InitializePlayer(Simulation::NpcPlayer&, const GameCore::Configuration::Player::Instance&, std::uint32_t agenda,
        std::span<const std::int32_t> camp_improvements, std::int32_t max_per_major,
        const std::function<void()>& initialize_signals = {});
    void OnGameStarted(std::span<const std::int32_t> region_order);
    void AcquireTechsAndCivics();
    [[nodiscard]] bool CanTribeTrainUnitNow(std::int32_t tribe, std::int32_t unit) const;
    void InitializeCampEvaluators(std::span<const std::int32_t> region_order);
    [[nodiscard]] std::int32_t GetPreviousCampDistanceFromPlot(std::int32_t plot) const;
    bool EvaluateCampLocation(std::int32_t plot, CampLocationEvaluation& result) const;
    bool EvaluateRegionPlot(const GameCore::Map::IInstance::Plot&, CampLocationEvaluation&, std::int32_t&) const;
    void VisitCampNeighbor(std::int32_t center, const GameCore::Map::IInstance::Plot&, std::int32_t human_limit,
                           std::int32_t& farthest, bool& blocked) const;
    void VisitCoast(const GameCore::Map::IInstance::Plot&, std::int32_t& count, bool& sea) const;
    void VisitResource(const GameCore::Map::IInstance::Plot&, std::int32_t resource, bool& found, const GameCore::Map::IInstance::Plot*& last) const;
    [[nodiscard]] bool IsCoastalPlot(std::int32_t plot) const;
    std::int32_t FindTribeOfType(std::int32_t type, bool allow_reuse, GameCore::Random&) const;
    void OnImprovementCreated(std::int32_t plot, std::int32_t type, GameCore::Random&);
    void CreateCamps(GameCore::Random&);
    void DoTurnActivate(std::int32_t priority, bool first, GameCore::Random& gameplay);

public:
    void AdjustForceNeeded(int tribe, unsigned int & numMelee, unsigned int & numRanged, unsigned int & numSiege, unsigned int & numSupport, GameCore::HandicapTypes handicap, bool raidingForce) const;
    GameCore::Definition::BarbarianAttackForceReference GetAttackForceForTribe(int tribe, GameCore::HandicapTypes targetHandicap, bool raidingForce) const;
    // XP2 declaration 0x28332c0
    // XP2 declaration 0x28333e0
    void Destruct();
};

} // namespace GameCore::Barbarian

namespace Simulation {

struct FreeCitySite {
    GameCore::City::BuildQueue& queue;
    const GameCore::City::Buildings& buildings;
    std::vector<std::int32_t> city_plots{}; // CityHexspace order, -1 for absent.
    std::vector<std::optional<PlotCoord>> all_pillaged{}; // By district definition.
    std::function<bool(ProductionItem)> can_build{};
    std::function<bool(ProductionItem, PlotCoord)> can_request{};
    std::function<void(ProductionItem, PlotCoord)> request{};
};

// Resolve CanTrain and CanConstruct against the city before ownership changes.
struct FreeCityTransfer {
    std::int32_t owner;
    PlotCoord location;
    std::int32_t urban_defenses = 0;
    std::vector<std::int32_t> outer_defense_hp{};
    std::function<bool(std::int32_t)> can_train{}, can_construct{};
};

}

namespace GameCore::FreeCities {

struct Instance {
    Instance();
    Instance(const Instance&) = default;
    Instance(Instance&&) noexcept;
    Instance& operator=(const Instance&) = default;
    Instance& operator=(Instance&&) = default;
    Simulation::NpcPlayer* parent = nullptr;
    std::int32_t index = -1;
    Simulation::PlotCoord location{-9999, -9999};
    bool alive = false;
    std::int32_t turns_since_unit = 0, urban_defenses = 0, retaliation_target = -1;
    std::uint32_t retaliation_tree = 0xffffffff;
    std::vector<bool> buildable_units{}, buildable_walls{};
    void Reset(Simulation::NpcPlayer&);
    void Uninitialize(Simulation::NpcPlayer&);
    [[nodiscard]] std::int32_t GetUrbanDefenses() const;
    void Initialize(Simulation::NpcPlayer&, const Simulation::FreeCityTransfer&, std::int32_t id);
    void SetAlive(Simulation::NpcPlayer&, bool value);
    [[nodiscard]] bool NearbyTarget(const GameCore::Player::Instance&, const AI::AiTarget&) const;
    std::vector<Simulation::NpcUnit*> CreateUnits(Simulation::NpcPlayer&, std::string_view tag, Simulation::PlotCoord center,
                                      std::int32_t radius, std::int32_t count);
    void VisitUnitSite(Simulation::NpcPlayer&, const GameCore::Map::IInstance::Plot&, std::int32_t type, std::int32_t count,
                       std::vector<Simulation::NpcUnit*>& created);
    void OnTurnActivate(Manager&, GameCore::Random&);

public:
    void InitializeSignals();
    // XP2 declaration 0x294bc20
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x294cbd0
    bool StartRetaliationBehaviorTree(GameCore::PlayerTypes target);
    // XP2 declaration 0x29507b0
    void Destruct();
    const Simulation::PlotCoord& GetLocation() const;
    int GetIndex() const;
    int GetX() const;
    int GetY() const;
};

struct Manager final : Simulation::Components::Component {
    using Simulation::Components::Component::Initialize;
    using Simulation::Components::Component::InitializePlayer;
    Manager();
    explicit Manager(Simulation::NpcPlayer* owner) : Manager() { player = owner; }
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    Simulation::NpcPlayer* player = nullptr;
    std::int32_t control_priority = 4;
    std::vector<Instance> cities{};
    std::function<Simulation::FreeCitySite*(Simulation::PlotCoord)> city_at{};
    Simulation::NpcGame* game = nullptr;
    std::uint64_t archive_id = 0xffffffff;
    std::array<Simulation::NpcGame::Handle, 6> handles{};
    std::function<void(Instance&, std::int32_t)> start_retaliation{};
    void Initialize(Simulation::NpcGame&);
    void InitializeSignals();
    void UninitializeSignals();
    void Reset();
    void Uninitialize() override;
    [[nodiscard]] Simulation::PlotCoord GetFreeCityLocation(std::int32_t owner, std::int32_t index) const;
    [[nodiscard]] const Instance* GetFreeCityAt(Simulation::PlotCoord) const;
    void RetaliateForCityAt(Simulation::PlotCoord, std::int32_t target);
    void OnImprovementPillaged(const GameCore::Map::IInstance::Plot&);
    void OnBuildingPillaged(const Simulation::PlotYield::CityState*, bool pillaged);
    void OnDistrictPillaged(const GameCore::Map::IInstance::Plot* district);
    void OnCombatOccurred(std::int32_t attacker, std::int32_t defender,
                          const GameCore::Map::IInstance::Plot* defending_district);
    void InitializePlayer(Simulation::NpcPlayer&, const GameCore::Configuration::Player::Instance&,
        const std::function<void(std::int32_t)>& reveal_all, const std::function<void()>& initialize_signals = {});
    void OnCityTransferred(const Simulation::FreeCityTransfer&, std::int32_t new_owner);
    void DoTurnActivate(std::int32_t priority, bool first, GameCore::Random& gameplay);

public:
    // XP2 declaration 0x294dd90
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x294de10
    static GameCore::FreeCities::Manager * CreateComponent();
    // XP2 declaration 0x294ede0
    // XP2 declaration 0x294ee70
    void Destruct();
    [[nodiscard]] const Simulation::NpcPlayer& GetPlayer() const;
};

} // namespace GameCore::FreeCities
