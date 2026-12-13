#pragma once

#include "c6/plot_yield.hpp"
#include "c6/game_components.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace c6 {

namespace capabilities { class Manager; }
namespace diplomacy { struct DiplomaticRelations; }
namespace initialization { struct StartingGrants; struct GrantPlayer; struct StartingUnit; }
struct TurnUnit;
struct BarbarianManager;
struct ClanReports;
struct TribeLifecycle;
struct TribeConversion;
namespace builder { struct World; }
namespace unit_lifetime { struct Manager; }
struct FreeCitiesManager;
namespace initialization { struct Slot; struct UnitContainer; }
struct Clans;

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
    using Receiver = std::variant<BarbarianManager*, FreeCitiesManager*, Clans*>;
    using Handle = std::function<void()>;
    std::function<Handle(Signal, Receiver)> subscribe{};
    const initialization::UnitContainer* occupants = nullptr;
    TribeConversion* conversion = nullptr;
    bool signals_available = true;
};

struct NpcUnit {
    std::uint32_t controller = 0xffffffff;
    std::int32_t tribe = -1, build_charges = 0, ai_type = -1;
    PlotCoord location{-9999, -9999};
    // Optional live record, owned by the player's unit roster.
    initialization::StartingUnit* record = nullptr;
    [[nodiscard]] std::int32_t GetAIType() const;
    void SetAIType(std::int32_t);
    void SetBarbarianTribeIndex(std::int32_t);
};

struct AIController {
    std::uint32_t id;
    bool has_callbacks = true, destroy = false;
    [[nodiscard]] std::uint32_t GetID() const noexcept;
    [[nodiscard]] bool IsValid() const noexcept;
    [[nodiscard]] bool ShouldDestroy() const noexcept;
    void MarkForDestroy() noexcept;

#if 0 // XP2 scaffold
// GameCore::AI::Control::Instance
public:
    // XP2 declaration 0x201cee0
    AIController();
    // XP2 declaration 0x201cf10
    ~AIController();
    // XP2 declaration 0x201cf20
    bool Initialize(GameCore::IDType id, GameCore::AI::Control::Callbacks * functionoid);
    // No separate body
    GameCore::AI::Control::ControlPriority GetRunPriority() const;
    // XP2 declaration 0x2021440
    GameCore::AI::Control::ControlPriority GetRecruitPriority() const;
    // XP2 declaration 0x200dc90
    GameCore::AI::Control::Callbacks & GetCallbacks() const;
    // No separate body
    void ChangeCallbacks(GameCore::AI::Control::Callbacks *);
    // XP2 declaration 0x213c870
    void SetRunPriority(GameCore::AI::Control::ControlPriority priority);
    // No separate body
    void SetRecruitPriority(GameCore::AI::Control::ControlPriority);
private:
    // XP2 declaration 0x201ce70
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x201ce00
    void Write(Serialization::OStream & stream) const;
#endif // XP2 scaffold
};

class TurnEffects;

enum class OffTurnStatus : std::int32_t { idle, more, stop };

struct AIControl {
    using CheckTime = std::function<OffTurnStatus()>;
    using OffTurnListener = std::function<OffTurnStatus(CheckTime)>;
    using Listener = std::function<void(std::int32_t, bool, Random&)>;
    enum class Step { start_timer, lock, process_ai, wait, unlock, report, end_processing };
    std::int32_t player = -1, priority = 4;
    bool human = false, running_as_human = false, has_out_of_turn_processing = false;
    std::vector<NpcUnit*> units{};
    std::vector<AIController> controllers{};
    std::uint32_t removing = 0xffffffff;
    bool suppress_off_turn = false;
    std::function<bool(std::int32_t)> begin_signal{};
    std::vector<std::function<bool(std::int32_t)>> update{};
    std::vector<std::function<void(std::int32_t)>> finish{};
    TurnEffects* timing = nullptr;
    std::function<double()> elapsed_seconds{};
    std::vector<std::variant<BarbarianManager*, FreeCitiesManager*, Listener>> listeners{};
    std::function<void(Step)> run{};
    std::function<bool()> off_turn_signal{};
    std::vector<std::function<bool(std::int32_t)>> begin{};
    std::vector<OffTurnListener> off_turn{};
    CheckTime check_time{};
    // A registration may outlive its control. Both remain at stable addresses.
    std::shared_ptr<void> signal_lifetime = std::make_shared<int>();
    [[nodiscard]] bool DispatchOffTurn();
    [[nodiscard]] bool Find(std::uint32_t id);
    [[nodiscard]] bool Find(std::uint32_t id) const;
    [[nodiscard]] std::int32_t GetPlayer() const noexcept;
    [[nodiscard]] bool HasOutOfTurnProcessing() const noexcept;
    [[nodiscard]] bool IsDoneTurn() const noexcept;
    void DestroyController(std::uint32_t id);
    void DestroyController(AIController& controller);
    void FreeUnits(std::uint32_t id);
    void GetMyUnits(std::uint32_t controller, std::vector<std::uint32_t>& result) const;
    void BeginTurn();
    void DoTurn(bool active, Random& gameplay);
    void DoTurnDeactivate(bool final);
    void DoTurnActivate(bool first, Random& gameplay);

#if 0 // XP2 scaffold
// GameCore::AI::Control::Manager
public:
    // XP2 declaration 0x201d2b0
    AIControl();
    // XP2 declaration 0x201d690
    ~AIControl();
    // XP2 declaration 0x201d9a0
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x201dde0
    void InitializePostLoad();
    // XP2 declaration 0x201d810
    void Uninitialize();
    // XP2 declaration 0x2018e10
    bool IsInitialized() const;
    // XP2 declaration 0x201e410
    GameCore::AI::Control::Instance * CreateController(GameCore::AI::Control::Callbacks * functionoid);
    // XP2 declaration 0x201f040
    void SubmitContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x201f0e0
    void DirectlyAddContract(GameCore::AI::Control::Contract * contract);
    // XP2 declaration 0x201f100
    void RemoveContract(GameCore::IDType id);
    // XP2 declaration 0x201f1e0
    GameCore::AI::Control::Contract * FindContract(GameCore::IDType id);
    // XP2 declaration 0x201f250
    bool CheckContract(GameCore::IDType id) const;
    // XP2 declaration 0x201dc60
    void OnUnitCreated(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x201dd70
    void OnPlayerConnectionChange(GameCore::PlayerTypes player);
    // XP2 declaration 0x201f3a0
    void GetMyCities(GameCore::IDType id, GameCore::IdList & cityList) const;
    // XP2 declaration 0x201f470
    void RecruitUnits(GameCore::AI::Control::ControlPriority priority, GameCore::IDType id, GameCore::AI::Control::UnitEvaluator * evaluator, int value, bool overrideLocks) const;
    // XP2 declaration 0x201f930
    void AssignCity(GameCore::IDType cityId, GameCore::IDType controlId) const;
private:
    // XP2 declaration 0x201dbd0
    void InitArchive();
    // XP2 declaration 0x201d0c0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x201cf80
    void Write(Serialization::OStream & stream) const;
#endif // XP2 scaffold
};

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
    plot_yield::Rules& world;
    const std::vector<NpcUnitDefinition>& definitions;
    std::vector<NpcUnit*> units{};
    std::function<bool(std::uint32_t)> tree_exists{};
    std::function<bool(std::int32_t plot)> occupied{};
    std::function<NpcUnit*(std::int32_t type, PlotCoord)> create{};
    std::function<void(NpcUnit&, bool, std::int32_t)> destroy{};
    std::function<bool(NpcUnit&, PlotCoord, std::uint32_t, PlotCoord&, std::uint32_t)> valid{};
    std::function<void(NpcUnit&, PlotCoord, std::uint32_t, std::uint32_t)> place{};
    std::function<void(NpcUnit&)> unit_created{};
    std::function<void(std::uint32_t, std::uint32_t)> destroy_tree{};
    std::function<std::optional<TreeTarget>(std::uint32_t)> tree_target{};
    std::function<void(std::uint32_t)> remove_tree{};
    bool initialized = true;
    // Keep one stable view per allocated unit until the host completes delayed cleanup.
    void BindUnits(unit_lifetime::Manager&, std::map<std::uint32_t, NpcUnit>& views);
};

struct NpcKnowledge {
    const research::GameTechs& technologies;
    const civics::GameCulture& civics;
    research::PlayerTechs& techs;
    civics::PlayerCulture& culture;
    research::ResearchEffects effects{};
    std::vector<bool> free_techs{}, free_civics{};
    std::int32_t tech_percent = 0;
};

struct NpcMajor {
    std::int32_t id;
    const research::PlayerTechs& techs;
    const civics::PlayerCulture& culture;
    bool human = false;
    std::int32_t handicap = -1;
    std::function<bool(PlotCoord)> revealed{};
};

struct CampPlot {
    std::int32_t region = -1, area_size = -1;
    bool visible = false, visible_to_major = false, can_have_camp = false;
    bool coastal_land = false, lake = false;
};

struct CampLocation {
    CampLocation();
    explicit CampLocation(std::int32_t value) : index(value) {}
    [[nodiscard]] std::int32_t GetPlotIndex() const;
    void SetPlotIndex(std::int32_t);
    bool operator==(const CampLocation&) const = default;
private:
    std::int32_t index;

#if 0 // XP2 scaffold
// GameCore::Barbarian::CampLocation
public:
    // XP2 declaration 0x2833270
    AutoVariableString toString() const;
    // No separate body
    CampLocation(const GameCore::Barbarian::CampLocation &);
    // No separate body
    CampLocation(GameCore::Barbarian::CampLocation &&);
    // XP2 declaration 0x28337f0
    GameCore::Barbarian::CampLocation & operator=(const GameCore::Barbarian::CampLocation & rhs);
    // XP2 declaration 0x2839610
    GameCore::Barbarian::CampLocation & operator=(GameCore::Barbarian::CampLocation && rhs);
#endif // XP2 scaffold
};

struct CampSite {
    CampSite();
    CampSite(std::int32_t plot, std::int32_t score) : index(plot), score_q8(score) {}
    static bool LowerScore(const CampSite&, const CampSite&);
    std::int32_t index = -1, score_q8 = -256;
    [[nodiscard]] bool operator<(const CampSite& other) const;

#if 0 // XP2 scaffold
// GameCore::Barbarian::CampLocationEvaluation
public:
    // XP2 declaration 0x283cc80
    CampSite(GameCore::Barbarian::CampLocationEvaluation &&);
    // XP2 declaration 0x283ce40
    GameCore::Barbarian::CampLocationEvaluation & operator=(const GameCore::Barbarian::CampLocationEvaluation &);
    // XP2 declaration 0x283d590
    GameCore::Barbarian::CampLocationEvaluation & operator=(GameCore::Barbarian::CampLocationEvaluation &&);
    // XP2 declaration 0x2831f50
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct CampRegion {
    std::int32_t id;
    std::vector<CampSite> sites;
    bool has_location = false, complete = false;
    void Execute(const BarbarianManager& manager);

#if 0 // XP2 scaffold
// GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>
public:
    // XP2 declaration 0x283c600
    RegionEvaluator(GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> &&);
    // XP2 declaration 0x283c730
    // XP2 declaration 0x283c760
    virtual ~RegionEvaluator();  // virtual slot 0
    // XP2 declaration 0x283dc10
    RegionEvaluator();
    // XP2 declaration 0x2832ad0
    void Initialize(GameCore::PlayerTypes player, GameCore::IDType region, c6::CampRegion::EvalFcn evaluator, c6::CampRegion::InitFcn initializor);
    // No separate body
    void InitializeFromLoad(c6::CampRegion::EvalFcn);
    // No separate body
    void Reset();
    // No separate body
    GameCore::IDType GetRegion() const;
    // No separate body
    bool IsReady() const;
    // XP2 declaration 0x2832db0
    bool HasLocation() const;
    // XP2 declaration 0x2832e10
    c6::CampRegion::iterator begin();
    // No separate body
    c6::CampRegion::const_iterator begin() const;
    // XP2 declaration 0x2832e00
    c6::CampRegion::iterator end();
    // No separate body
    c6::CampRegion::const_iterator end() const;
    // XP2 declaration 0x2832df0
    GameCore::Barbarian::CampLocationEvaluation & back();
    // XP2 declaration 0x2832dc0
    const GameCore::Barbarian::CampLocationEvaluation & back() const;
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
protected:
    // XP2 declaration 0x283ce30
    int & Scratchpad();
#endif // XP2 scaffold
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
};

struct TribeName {
    std::int32_t type;
    std::optional<std::int32_t> scouts{}, military{}, interval{}, ranged_percent{}, raid_boldness{};
    std::optional<std::uint32_t> raid_operation{};
    std::optional<std::string> scouting_request{};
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

#if 0 // XP2 scaffold
// GameCore::Barbarian::Instance::ClanPlayerStats
public:
    // XP2 declaration 0x282a970
    ~ClanPlayerStats();
    // XP2 declaration 0x282a9f0
    GameCore::Barbarian::Instance::ClanPlayerStats & operator=(const GameCore::Barbarian::Instance::ClanPlayerStats &);
    // XP2 declaration 0x282ad90
    ClanPlayerStats(const GameCore::Barbarian::Instance::ClanPlayerStats &);
    // XP2 declaration 0x282b140
    ClanPlayerStats(GameCore::Barbarian::Instance::ClanPlayerStats &&);
    // XP2 declaration 0x282b510
    GameCore::Barbarian::Instance::ClanPlayerStats & operator=(GameCore::Barbarian::Instance::ClanPlayerStats &&);
    // XP2 declaration 0x2829cf0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

using InciteTargets = std::vector<std::pair<std::int32_t, std::int32_t>>;
bool HigherInciteWeight(const InciteTargets::value_type&, const InciteTargets::value_type&);
void StableSortItems(InciteTargets&);

struct ClanProperties {
    std::optional<std::int32_t> last_raid{}, last_bribe{}; // 0x2e7b14d7, 0x0e6087ac
    std::optional<std::int32_t> last_hire{}, last_incite{}; // 0x5e92bc93, 0x7aecdbb9
    std::optional<std::int32_t> inciter{}, incited_against{}; // 0x7597d9a4, 0x0b1365e2
};

struct BarbarianTribe : ClanProperties {
    BarbarianTribe(const BarbarianTribe&) = default;
    BarbarianTribe& operator=(const BarbarianTribe&) = default;
    BarbarianTribe(BarbarianTribe&&);
    BarbarianTribe& operator=(BarbarianTribe&&) = default;
    BarbarianTribe();
    std::int32_t index = -1, name = -1;
    PlotCoord camp{-9999, -9999};
    bool alive = false;
    std::int32_t rampage_target = -1, turns_in_enemy_territory = 0;
    std::int32_t boldness = 0, max_scouts = 1, scouts = 0, turns_since_scout_death = 0;
    std::int32_t max_military = 5, military = 0;
    std::uint32_t scouting_tree = 0xffffffff, raiding_tree = 0xffffffff, attack_tree = 0xffffffff;
    std::vector<TribeCity> scouted{}, raided{};
    std::int32_t raid_score = 0, turns_since_spawn = 0, percent_ranged = 25, interval = 15;
    std::vector<std::string> needed{};
    std::int32_t melee = 0, ranged = 0, siege = 0, support = 0;
    std::vector<std::int32_t> clan_techs{}, bribes{};
    std::vector<ClanPlayerStats> stats{};
    InciteTargets incite_targets{};
    std::int32_t steal_cooldown = -1, conversion = 0, local_food = 0;
    [[nodiscard]] const ClanProperties& GetDynamicProperties() const;
    ClanProperties& EditDynamicProperties();
    [[nodiscard]] std::int32_t GetLocalFoodYield() const;
    [[nodiscard]] std::int32_t GetRaidScore() const;
    [[nodiscard]] std::int32_t GetRampageTarget() const;
    [[nodiscard]] bool HasUnit(const BarbarianManager&, std::string_view tag) const;
    void SetRequiredSpawn(const std::vector<std::string>&);
    void InitializeSignals();
    void OnCitySpotted(BarbarianManager&, const NpcUnit&, const plot_yield::CityState*);
    void OnBehaviorTreeNotice(BarbarianManager&, std::uint32_t);
    void VisitUnitSite(NpcPlayer&, const Map::Plot&, std::int32_t type, std::int32_t count,
                       std::vector<NpcUnit*>& created);
    void VisitFoodPlot(const plot_yield::Rules&, const Map::Plot*);
    [[nodiscard]] bool IsAlive() const;
    void SetAlive(bool);
    [[nodiscard]] std::int32_t GetTribeNameType() const;
    void OnUnitDied(const BarbarianManager&, const initialization::StartingUnit&);
    void ExpelForeignUnitsFromCamp(TribeLifecycle&);
    void ExpelTribeUnitsFromPlayerTerritory(TribeLifecycle&, std::int32_t player);
    void SetRampageTarget(std::int32_t player);
    [[nodiscard]] initialization::StartingUnit* FindFirstRansomUnit(
        initialization::GrantPlayer& barbarians, std::int32_t player) const;
    void Reset(NpcPlayer&);
    void Uninitialize(NpcPlayer&);
    void Initialize(BarbarianManager&, std::int32_t id, std::int32_t tribe_name, PlotCoord location);
    void SetWarriorSpawnRate(const BarbarianManager&, std::int32_t turns);
    void RecalculateLocalFoodYield(const plot_yield::Rules& world);
    [[nodiscard]] bool IsConversionEnabled() const;
    [[nodiscard]] bool HasClanTech(std::int32_t tech) const;
    void SetHasClanTech(std::int32_t tech, bool value);
    void StealTech(BarbarianManager&, std::int32_t tech);
    [[nodiscard]] std::int32_t FindBestAvailableUnit(const BarbarianManager&, std::string_view tag) const;
    std::vector<NpcUnit*> CreateUnits(BarbarianManager&, std::string_view tag, PlotCoord center,
                                      std::int32_t radius, std::int32_t count, bool exact = false);
    bool CreateDefender(BarbarianManager&, PlotCoord);
    bool CreateScouts(BarbarianManager&, PlotCoord, std::int32_t radius, std::int32_t count);
    bool CreateBonusUnits(BarbarianManager&, PlotCoord, std::int32_t radius);
    bool CreateMeleeUnit(BarbarianManager&, PlotCoord, std::int32_t radius);
    bool CreateRangedUnit(BarbarianManager&, PlotCoord, std::int32_t radius);
    bool CreateSiegeUnit(BarbarianManager&, PlotCoord, std::int32_t radius);
    bool CreateSupportUnit(BarbarianManager&, PlotCoord, std::int32_t radius);
    [[nodiscard]] std::int32_t GetTribeType(const BarbarianManager&) const;
    [[nodiscard]] std::int32_t GetTribeIndex() const;
    [[nodiscard]] const ClanPlayerStats& GetStats(std::int32_t player) const;
    ClanPlayerStats& EditStats(std::int32_t player);
    [[nodiscard]] const TribeName* GetTribeNameReference(const BarbarianManager&) const;
    [[nodiscard]] std::int32_t GetConversionPoints() const;
    [[nodiscard]] std::int32_t GetConversionPercent(const TribeConversion&) const;
    void SetConversionEnabled(TribeConversion&, bool);
    void SetConversionPoints(BarbarianManager&, std::int32_t value);
    void ChangeConversionPoints(BarbarianManager&, std::int32_t delta);
    [[nodiscard]] std::int32_t GetRaidingTarget(const NpcPlayer&) const;
    [[nodiscard]] std::int32_t GetAttackTarget(const NpcPlayer&) const;
    void SetPlayerBribeTurnsRemaining(NpcPlayer&, std::int32_t player, std::int32_t turns);
    void ChangePlayerBribeTurnsRemaining(NpcPlayer&, std::int32_t player, std::int32_t delta);
    [[nodiscard]] std::int32_t GetPlayerBribeTurnsRemaining(std::int32_t player) const;
    [[nodiscard]] PlotCoord GetCampLocation() const;
    [[nodiscard]] InciteTargets GetInciteTargets() const;
    void AddInciteTarget(std::int32_t player);
    [[nodiscard]] InciteTargets GetAvailableInciteTargetsForPlayer(
        std::int32_t player, const diplomacy::DiplomaticRelations&) const;
    [[nodiscard]] std::int32_t SelectInciteTarget(std::int32_t player, const diplomacy::DiplomaticRelations&) const;
    void ResetRaidScore();
    bool StartRaidingBehaviorTree(BarbarianManager&, const TribeTarget&);
    bool StartCityAttackBehaviorTree(BarbarianManager&, const TribeTarget&);
    void OnTurnActivate(BarbarianManager&, Random&);

#if 0 // XP2 scaffold
// GameCore::Barbarian::Instance
public:
    // XP2 declaration 0x2838390
    ~BarbarianTribe();
    // XP2 declaration 0x2827970
    const GameCore::City::Instance * GetNearestPlayerCity(int iMaxDistance, GameCore::PlayerTypes eOwner) const;
    // XP2 declaration 0x2825470
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x2827590
    void AdjustForceNeeded(uint & numMelee, uint & numRanged, uint & numSiege, uint & numSupport, GameCore::HandicapTypes handicap, bool raidingForce) const;
    // XP2 declaration 0x28276a0
    const GameCore::Definition::BarbarianAttackForce * GetAttackForceForTribe(GameCore::HandicapTypes targetHandicap, bool raidingForce) const;
#endif // XP2 scaffold
};

struct UniqueUnitClaim {
    std::int32_t unit = -1, tribe = -1, turn = -1;
};

struct Clans {
    static bool IsActive(const capabilities::Manager&);
    static void OnViewForeignUnit(BarbarianManager&, bool active, const TurnUnit*, const Map::Plot*,
                                  const initialization::StartingGrants&);
    static void OnForeignUnitMovedNearCamp(BarbarianManager&, bool active, const TurnUnit*, const Map::Plot*);
    std::int32_t increment_chance, interval, variance;
    std::function<std::int32_t(std::int32_t plot)> select_type{};
    std::function<bool(const BarbarianTribe&, std::int32_t unit)> can_train{};
    std::function<std::int32_t(BarbarianTribe&)> best_tech{};
    std::function<void(BarbarianTribe&, std::int32_t)> expired{}, stolen{};
    std::function<void(bool)> activate{};
    std::function<void()> game_started{};
    std::function<void(BarbarianTribe&, std::int32_t)> conversion_changed{}, raided{}, bribed{};
    ClanReports* reports = nullptr;
    std::vector<UniqueUnitClaim> unique_claims{};
    [[nodiscard]] std::int32_t GetUniqueUnitClaimTribe(std::int32_t type) const;
    [[nodiscard]] std::int32_t SelectBestTribeHireUnit(const BarbarianManager&, const BarbarianTribe&) const;
    std::function<void(BarbarianTribe&, std::int32_t, std::int32_t)> hired{}, incited{};
    std::function<void(BarbarianTribe&, initialization::StartingUnit&, std::int32_t)> ransomed{};
    std::function<void(std::int32_t tribe)> destroyed_log{};
    BarbarianManager* manager = nullptr;
    std::array<NpcGame::Handle, 13> handles{};
    void Initialize(BarbarianManager&);
    void SubscribeToSignals();
    void UnsubscribeFromSignals();
    void Uninitialize();
    void OnTribeDestroyed(const BarbarianTribe*);
    [[nodiscard]] bool IsClanExcludeUnitType(const NpcPlayer&, std::int32_t type) const;

#if 0 // XP2 scaffold
// GameCore::Barbarian::ClansManager
// Native 0x8: GameCore::Message::Handle m_kOnTribeCreated;
// Native 0x18: GameCore::Message::Handle m_kOnTribeDestroyed;
// Native 0x28: GameCore::Message::Handle m_kOnTribeStoleTech;
// Native 0x38: GameCore::Message::Handle m_kOnTribeClaimedUniqueUnit;
// Native 0x48: GameCore::Message::Handle m_kOnTribeConvertedToCiv;
// Native 0x58: GameCore::Message::Handle m_kOnTribeRaided;
// Native 0x68: GameCore::Message::Handle m_kOnTribeHired;
// Native 0x78: GameCore::Message::Handle m_kOnTribeBribed;
// Native 0x88: GameCore::Message::Handle m_kOnTribeBribeExpired;
// Native 0x98: GameCore::Message::Handle m_kOnTribeRansomed;
// Native 0xa8: GameCore::Message::Handle m_kOnTribeIncited;
// Native 0xb8: GameCore::Message::Handle m_kOnCityBuilt;
// Native 0xc8: GameCore::Message::Handle m_kOnGameTurnEnded;
// Native 0xd8: GameCore::ParentPtr<GameCore::Barbarian::Manager> m_pBarbarianManager;
// Native 0xe0: GameCore::Barbarian::UniqueUnitClaimList m_aUniqueUnitClaims;
// Native 0x100: int m_iUniqueUnitClaimCounter;
// Native 0x104: int m_iConversionPointThreshold;
public:
    // XP2 declaration 0x283b040
    ~Clans();
    // XP2 declaration 0x283b160
    GameCore::Barbarian::ClansManager & operator=(GameCore::Barbarian::ClansManager &&);
    // XP2 declaration 0x2636e20
    Clans();
    // XP2 declaration 0x263c5c0
    void LogEvent(int iTribeIndex, String::Basic sEvent);
    // XP2 declaration 0x2638c40
    GameCore::BarbarianTribeTypes SelectTribeTypeForPlot(GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2638d60
    int GetTribePriorityForPlot(GameCore::BarbarianTribeTypes eTribeType, GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2638ec0
    static bool TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet * pkSetInfo, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x263a260
    GameCore::TechTypes GetBestTechStealForTribe(GameCore::Barbarian::Instance * pkTribe) const;
    // No separate body
    void LogClanSpawned(GameCore::Barbarian::Instance &);
    // No separate body
    void LogClanDestroyed(GameCore::Barbarian::Instance &);
    // XP2 declaration 0x263c7a0
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x263b250
    void OnTribeClaimedUniqueUnit(GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnit);
    // XP2 declaration 0x263b140
    void OnTribeStoleTech(GameCore::Barbarian::Instance * pkTribe, GameCore::TechTypes eTech);
    // XP2 declaration 0x263b360
    void OnTribeConvertedToCiv(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x263c460
    void OnGameTurnEnded(uint uiCurrentTurn);
    // XP2 declaration 0x26376a0
    void InitializeLogging();
    // XP2 declaration 0x2638560
    void LogStats();
#endif // XP2 scaffold
};

struct BarbarianManager : components::Component {
    using components::Component::InitializePlayer;
    BarbarianManager();
    static const BarbarianManager* Get(const components::Game&);
    static BarbarianManager* Edit(components::Game&);
    static void RegisterComponent(components::Game&, const char*, components::Factory);
    static std::unique_ptr<BarbarianManager> CreateComponent();
    void InitializePostLoad() override;
    [[nodiscard]] const std::vector<BarbarianTribe>& GetTribes() const;
    std::vector<BarbarianTribe>& EditTribes();
    [[nodiscard]] const Clans* GetClansManager() const;
    Clans* EditClansManager();
    [[nodiscard]] std::int32_t GetTribeType(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetRaidScoreForTribe(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetRampageTarget(std::int32_t index) const;
    [[nodiscard]] bool IsDefender(std::int32_t type) const;
    void GetRampagingTribes(std::vector<std::int32_t>&) const;
    void IncrementTurnsInTerritory(std::int32_t index, bool reset);
    void ChangeSpawnRate(std::int32_t index, std::int32_t turns);
    void SetNeededSpawns(std::int32_t index, const std::vector<std::string>& tags);
    std::int32_t CreateTribeOfType(std::int32_t type, std::int32_t plot, Random&);
    std::int32_t CreateSpecificTribe(std::int32_t name, std::int32_t plot);
    bool CreateTribeUnits(std::int32_t index, std::string_view tag, std::int32_t count,
                          std::int32_t plot, std::int32_t radius);
    bool StartOperationWithCityTarget(std::int32_t index, const char* operation,
                                      std::int32_t owner, std::uint32_t city_id);
    std::function<bool()> forces_analyzed{};
    std::function<void()> evaluate_operations{}, wait_for_jobs{};
    builder::World* build = nullptr;
    void BindCamps(builder::World&);
    void UnitSawPlot(const initialization::StartingUnit&, const Map::Plot&);
    NpcPlayer* player = nullptr;
    NpcKnowledge* knowledge = nullptr;
    std::int32_t control_priority = 4, current_turn = 0, boldness_per_turn = 0;
    Economic economic{100};
    Clans* clans = nullptr;
    std::vector<NpcMajor> alive_majors{};
    std::vector<TribeType> types{};
    std::vector<TribeName> names{};
    std::vector<BarbarianTribe> tribes{};
    std::vector<CampPlot> plots{};
    std::vector<CampRegion> regions{};
    std::vector<CampLocation> previous_camps{};
    std::uint32_t desired_camps = 0, num_camps = 0, total_camps_placed = 0;
    std::int32_t improvement = -1, first_percent = 0, min_city = 0, min_camp = 0, extra_distance = 0;
    bool ignore_improvement = false, create_initial_units = true;

    // Set the improvement and return whether the creation signal fires.
    std::function<bool(std::int32_t plot, std::int32_t improvement, std::int32_t owner)> set_improvement{};
    std::function<void(std::int32_t player, PlotCoord)> notify{};
    std::function<void(BarbarianTribe&)> tribe_created{};
    std::function<std::optional<TribeTarget>(TribeCity)> city{};
    std::function<TribeOperation*(std::uint32_t operation, PlotCoord, bool)> start{};
    std::function<std::uint32_t(std::uint32_t tree, const BarbarianTribe&, const TribeTarget&)> assign{};
    std::function<void(bool attack, std::int32_t name, const TribeTarget&)> operation_started{};

    std::vector<std::int32_t> allowed_raid_turn{};
    std::function<void(BarbarianTribe&)> tribe_destroyed{};
    std::int32_t boldness_per_scout_lost = 0, boldness_per_unit_lost = 0, boldness_per_kill = 0;
    NpcGame* game = nullptr;
    std::uint64_t archive_id = 0xffffffff;
    std::vector<std::int32_t> defender_types{};
    std::array<NpcGame::Handle, 9> handles{};
    void Initialize(NpcGame&);
    void InitializeSignals();
    void Reset();
    void Uninitialize() override;
    // Optional whole-listener overrides for hosts with existing signal wiring.
    std::function<void(BarbarianTribe&, std::uint32_t)> tree_notice{};
    AIControl* control = nullptr;
    std::function<const plot_yield::CityState*(std::uint32_t)> notice_city{};
    // Caller supplies the controller ID or UINT32_MAX. No strategy runs here.
    std::function<std::uint32_t(std::string_view, std::int32_t priority, const BarbarianTribe&,
        const NpcUnit&, const plot_yield::CityState&, std::int32_t difficulty)> scouting_order{};
    std::function<void(std::int32_t name, const plot_yield::CityState&)> spotted_signal{};
    std::function<void(std::uint32_t, WorkerCityID, const initialization::StartingUnit&)> spotted_report{};
    std::int32_t max_throttle_per_raid = 0, lower_throttle_per_difficulty = 0;
    std::function<std::int32_t(std::int32_t owner)> handicap{};
    std::function<void(BarbarianTribe&, const NpcUnit&, const plot_yield::CityState*)> city_spotted{};
    void OnCitySpotted(const NpcUnit&, const Map::Plot&);
    void OnBehaviorTreeNotice(std::uint32_t tree, std::int32_t index);
    [[nodiscard]] const BarbarianTribe* GetRaidingTribe(std::int32_t target) const;
    [[nodiscard]] const BarbarianTribe* GetAttackingTribe(std::int32_t target) const;
    [[nodiscard]] PlotCoord GetCampForTribe(std::int32_t owner, std::int32_t index) const;
    void OnCombatOccurred(const initialization::StartingUnit* attacker, const initialization::StartingUnit* defender);
    void OnPillage(const initialization::StartingUnit*, std::int32_t improvement, std::int32_t building,
                   std::int32_t district, std::int32_t plot);
    void OnImprovementDestroyed(const unit_lifetime::Manager&, const Map::Plot&, std::int32_t owner,
                                std::int32_t type, bool pillaged);
    void RemoveTribe(builder::World&, std::int32_t index);
    [[nodiscard]] NpcPlayer* GetPlayer() const;
    [[nodiscard]] bool IsPlotBarbarianCamp(const Map::Plot*) const;
    [[nodiscard]] const BarbarianTribe* GetTribe(std::int32_t index) const;
    BarbarianTribe* EditTribe(std::int32_t index);
    BarbarianTribe* GetTribe(std::int32_t index);
    [[nodiscard]] const BarbarianTribe* GetTribeByCampLocation(PlotCoord) const;
    BarbarianTribe* EditTribeByCampLocation(PlotCoord);
    BarbarianTribe* GetTribeByCampLocation(PlotCoord);
    void InitializePlayer(NpcPlayer&, const initialization::Slot&, std::uint32_t agenda,
        std::span<const std::int32_t> camp_improvements, std::int32_t max_per_major,
        const std::function<void()>& initialize_signals = {});
    void OnGameStarted(std::span<const std::int32_t> region_order);
    void AcquireTechsAndCivics();
    [[nodiscard]] bool CanTribeTrainUnitNow(std::int32_t tribe, std::int32_t unit) const;
    void InitializeCampEvaluators(std::span<const std::int32_t> region_order);
    [[nodiscard]] std::int32_t GetPreviousCampDistanceFromPlot(std::int32_t plot) const;
    bool EvaluateCampLocation(std::int32_t plot, CampSite& result) const;
    bool EvaluateRegionPlot(const Map::Plot&, CampSite&, std::int32_t&) const;
    void VisitCampNeighbor(std::int32_t center, const Map::Plot&, std::int32_t human_limit,
                           std::int32_t& farthest, bool& blocked) const;
    void VisitCoast(const Map::Plot&, std::int32_t& count, bool& sea) const;
    void VisitResource(const Map::Plot&, std::int32_t resource, bool& found, const Map::Plot*& last) const;
    [[nodiscard]] bool IsCoastalPlot(std::int32_t plot) const;
    std::int32_t FindTribeOfType(std::int32_t type, bool allow_reuse, Random&) const;
    void OnImprovementCreated(std::int32_t plot, std::int32_t type, Random&);
    void CreateCamps(Random&);
    void DoTurnActivate(std::int32_t priority, bool first, Random& gameplay);

#if 0 // XP2 scaffold
// GameCore::Barbarian::Manager
public:
    // XP2 declaration 0x28332c0
    // XP2 declaration 0x28333e0
    virtual ~BarbarianManager();  // virtual slot 0
    // XP2 declaration 0x282ea30
    void AdjustForceNeeded(int tribe, uint & numMelee, uint & numRanged, uint & numSiege, uint & numSupport, GameCore::HandicapTypes handicap, bool raidingForce) const;
    // XP2 declaration 0x282eb00
    GameCore::Definition::BarbarianAttackForceReference GetAttackForceForTribe(int tribe, GameCore::HandicapTypes targetHandicap, bool raidingForce) const;
#endif // XP2 scaffold
};

struct FreeCitySite {
    CityBuildQueue& queue;
    const CityBuildings& buildings;
    std::vector<std::int32_t> city_plots{}; // CityHexspace order, -1 for absent.
    std::vector<std::optional<PlotCoord>> all_pillaged{}; // By district definition.
    std::function<bool(ProductionItem)> can_build{};
    std::function<bool(ProductionItem, PlotCoord)> can_request{};
    std::function<void(ProductionItem, PlotCoord)> request{};
};

struct FreeCityTarget {
    bool high_priority_unit;
    const NpcUnit* unit;
};

// Resolve CanTrain and CanConstruct against the city before ownership changes.
struct FreeCityTransfer {
    std::int32_t owner;
    PlotCoord location;
    std::int32_t urban_defenses = 0;
    std::vector<std::int32_t> outer_defense_hp{};
    std::function<bool(std::int32_t)> can_train{}, can_construct{};
};

struct FreeCity {
    FreeCity();
    FreeCity(const FreeCity&) = default;
    FreeCity(FreeCity&&) noexcept;
    FreeCity& operator=(const FreeCity&) = default;
    FreeCity& operator=(FreeCity&&) = default;
    NpcPlayer* parent = nullptr;
    std::int32_t index = -1;
    PlotCoord location{-9999, -9999};
    bool alive = false;
    std::int32_t turns_since_unit = 0, urban_defenses = 0, retaliation_target = -1;
    std::uint32_t retaliation_tree = 0xffffffff;
    std::vector<bool> buildable_units{}, buildable_walls{};
    void Reset(NpcPlayer&);
    void Uninitialize(NpcPlayer&);
    [[nodiscard]] std::int32_t GetUrbanDefenses() const;
    void Initialize(NpcPlayer&, const FreeCityTransfer&, std::int32_t id);
    void SetAlive(NpcPlayer&, bool value);
    [[nodiscard]] bool NearbyTarget(const Map&, FreeCityTarget target) const;
    std::vector<NpcUnit*> CreateUnits(NpcPlayer&, std::string_view tag, PlotCoord center,
                                      std::int32_t radius, std::int32_t count);
    void VisitUnitSite(NpcPlayer&, const Map::Plot&, std::int32_t type, std::int32_t count,
                       std::vector<NpcUnit*>& created);
    void OnTurnActivate(FreeCitiesManager&, Random&);

#if 0 // XP2 scaffold
// GameCore::FreeCities::Instance
public:
    // XP2 declaration 0x29507b0
    ~FreeCity();
    // XP2 declaration 0x2cb2690
    int GetIndex() const;
    // XP2 declaration 0x2cb2630
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x2cb26a0
    int GetX() const;
    // XP2 declaration 0x2cb26b0
    int GetY() const;
    // XP2 declaration 0x294bc20
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x294bbc0
    void InitializeSignals();
    // XP2 declaration 0x294cbd0
    bool StartRetaliationBehaviorTree(GameCore::PlayerTypes target);
#endif // XP2 scaffold
};

struct FreeCitiesManager final : components::Component {
    using components::Component::Initialize;
    using components::Component::InitializePlayer;
    FreeCitiesManager();
    explicit FreeCitiesManager(NpcPlayer* owner) : FreeCitiesManager() { player = owner; }
    static const FreeCitiesManager* Get(const components::Game&);
    static FreeCitiesManager* Edit(components::Game&);
    NpcPlayer* player = nullptr;
    std::int32_t control_priority = 4;
    std::vector<FreeCity> cities{};
    std::vector<FreeCityTarget> targets{};
    std::function<FreeCitySite*(PlotCoord)> city_at{};
    NpcGame* game = nullptr;
    std::uint64_t archive_id = 0xffffffff;
    std::array<NpcGame::Handle, 6> handles{};
    std::function<void(FreeCity&, std::int32_t)> start_retaliation{};
    void Initialize(NpcGame&);
    void InitializeSignals();
    void UninitializeSignals();
    void Reset();
    void Uninitialize() override;
    [[nodiscard]] PlotCoord GetFreeCityLocation(std::int32_t owner, std::int32_t index) const;
    [[nodiscard]] const FreeCity* GetFreeCityAt(PlotCoord) const;
    void RetaliateForCityAt(PlotCoord, std::int32_t target);
    void OnImprovementPillaged(const Map::Plot&);
    void OnBuildingPillaged(const plot_yield::CityState*, bool pillaged);
    void OnDistrictPillaged(const Map::Plot* district);
    void OnCombatOccurred(std::int32_t attacker, std::int32_t defender,
                          const Map::Plot* defending_district);
    void InitializePlayer(NpcPlayer&, const initialization::Slot&,
        const std::function<void(std::int32_t)>& reveal_all, const std::function<void()>& initialize_signals = {});
    void OnCityTransferred(const FreeCityTransfer&, std::int32_t new_owner);
    void DoTurnActivate(std::int32_t priority, bool first, Random& gameplay);

#if 0 // XP2 scaffold
// GameCore::FreeCities::Manager
public:
    // XP2 declaration 0x294ede0
    // XP2 declaration 0x294ee70
    virtual ~FreeCitiesManager();  // virtual slot 0
    // XP2 declaration 0x294dd90
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x294de10
    static GameCore::FreeCities::Manager * CreateComponent();
    // XP2 declaration 0x2cead50
    const GameCore::Player::Instance & GetPlayer() const;
    // No separate body
    GameCore::Player::Instance & EditPlayer();
#endif // XP2 scaffold
};

} // namespace c6
