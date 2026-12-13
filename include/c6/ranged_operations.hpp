#pragma once

#include "c6/combat_results.hpp"
#include "c6/fortify.hpp"
#include "c6/unit_activation.hpp"
#include "c6/unit_operations.hpp"
#include "c6/village.hpp"

#include <map>

namespace c6 { struct FreeCitiesManager; struct PlayerBuildingProduction; }
namespace c6::city_range_attack { struct District; struct Manager; }
namespace c6::found_city { struct Player; struct Record; }
namespace c6::religion { struct GameReligion; }
namespace c6::diplomacy { struct DiplomaticRelations; }
namespace c6::unit_pillage { struct World; }
namespace c6::city_transfer { struct World; }
namespace c6::plot_yield { struct Plot; }
namespace c6::great_people { struct GreatPeople; class GreatPeoplePoints; }
namespace c6::melee_operations { struct War; struct Conquest; struct ReligiousCombat; }

namespace c6::stats { struct GameStats; }
namespace c6::ranged_operations {

namespace ops = skip_turn;
using Registry = unit_operations::Registry;
using Unit = movement::Unit;
using Site = movement::PlacementDistrict;

// Loaded in collection order. The row's position is its collection index.
struct PromotionClasses {
    std::vector<Hash> hashes{};
    [[nodiscard]] const Hash* Find(Hash index_or_hash) const;
    [[nodiscard]] Id GetTypeIndex(Hash index_or_hash) const;
    [[nodiscard]] Id GetIndex(Hash index_or_hash) const;

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>
public:
    // XP2 declaration 0x2247750
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> &&);
    // XP2 declaration 0x2247970
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a62c0
    void clear();
    // XP2 declaration 0x2315710
    void reserve(uint32_t count);
    // XP2 declaration 0x2315750
    void push_back(GameCore::Definition::UnitPromotionClass * value);
    // XP2 declaration 0x231f100
    c6::ranged_operations::PromotionClasses::iterator begin();
    // XP2 declaration 0x20e31e0
    c6::ranged_operations::PromotionClasses::const_iterator begin() const;
    // No separate body
    c6::ranged_operations::PromotionClasses::const_iterator cbegin() const;
    // XP2 declaration 0x231f110
    c6::ranged_operations::PromotionClasses::iterator end();
    // XP2 declaration 0x20e31f0
    c6::ranged_operations::PromotionClasses::const_iterator end() const;
    // No separate body
    c6::ranged_operations::PromotionClasses::const_iterator cend() const;
    // XP2 declaration 0x20e9c30
    const GameCore::Definition::UnitPromotionClass * At(uint32_t index) const;
    // XP2 declaration 0x21107d0
    const GameCore::Definition::UnitPromotionClass * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::UnitPromotionClass * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x20a2f70  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x20a2f60  stock catalog-lookup
    uint32_t GetCount() const;
#endif // XP2 scaffold
};

[[nodiscard]] Id GetEraOfPrereqs(const initialization::StartingGrants&, Id type);
[[nodiscard]] Id UnitEra(const initialization::StartingGrants&, Id type, Id owner);

// Borrow the same unit from all three managers. As in movement::Placement,
// combat, ranged_combat and bombard_combat on the mover are resolved values.
struct Actor {
    ops::Manager& orders;
    UnitMaintenance& maintenance;
    village::Experience xp;
    bool& attack_after_moving = xp.state.unit.attack_after_moving;
    bool target_air = false, free_cities = false;
    bool ignore_district_penalty = false, retreat_when_killed = false, force_retreat = false;

    bool cannot_attack = false;
    Id post_combat_heal = 0;
    Id anti_air_modifier = 0;
    bool bypass_walls = false, enable_wall_attack = false;
    std::map<Hash, std::uint8_t>& bypass_classes = xp.state.unit.bypass_classes;
    std::map<Hash, std::uint8_t>& wall_attack_classes = xp.state.unit.wall_attack_classes;

    void AddBypassWallsPromotionClass(Hash type, const PromotionClasses&);
    void RemoveBypassWallsPromotionClass(Hash type, const PromotionClasses&);
    [[nodiscard]] bool HasAnyBypassWallsPromotionClass() const;
    void AddEnableWallAttackPromotionClass(Hash type, const PromotionClasses&);
    void RemoveEnableWallAttackPromotionClass(Hash type, const PromotionClasses&);
    [[nodiscard]] bool HasAnyEnableWallAttackPromotionClass() const;
    [[nodiscard]] bool IsBypassWalls() const;
    [[nodiscard]] bool IsEnableWallAttack() const;
    [[nodiscard]] bool GetIgnoreRangedVsDistrictPenalty() const;
    [[nodiscard]] bool HasBypassWallsPromotionClass(Hash type, const PromotionClasses& classes) const;
    [[nodiscard]] bool HasEnableWallAttackPromotionClass(Hash type, const PromotionClasses& classes) const;

    [[nodiscard]] Id GetAntiAirCombat() const;

    [[nodiscard]] bool IsCannotAttack() const;
    [[nodiscard]] bool CanAttack() const;
    [[nodiscard]] bool IsSuicide() const;
    std::vector<Id>& points_per_kill = xp.state.unit.points_per_kill;
    std::vector<Id>& points_per_strength = xp.state.unit.points_per_strength;
    void ChangeBonusPointsPerKill(Id person_class, Id delta);
    void ChangeBonusPointsPerKillStrength(Id person_class, Id delta);
    [[nodiscard]] Id GetBonusPointsPerKill(Id person_class) const;
    [[nodiscard]] Id GetBonusPointsPerKillStrength(Id person_class) const;
    [[nodiscard]] Id GetEra(const initialization::StartingGrants&) const;
    [[nodiscard]] Id GetPostCombatHeal() const;
    [[nodiscard]] Id GetRange() const;
    [[nodiscard]] Id GetFormationUnitCount() const;
    [[nodiscard]] bool GetCanAttackAfterMoving() const;
    [[nodiscard]] bool GetCanMoveAfterAttacking() const;
    [[nodiscard]] Id GetAttacksRemaining() const;
    bool ChangeAttacksRemaining(Id delta);
    void SyncMovesRemaining(movement::Player&, movement::Reporter&) const;
};

// DefenseModifier from each terrain and feature definition in collection order.
struct PlotDefense {
    std::vector<Id> terrains{}, features{};
    [[nodiscard]] Id GetDefenseModifier(const plot_yield::Plot&) const;
};

struct VictoryBonuses {
    great_people::GreatPeoplePoints* points = nullptr;
};

struct PlayerWalls {
    const PlayerBuildingProduction* buildings = nullptr;
    std::vector<Id> attack_by_class{}, same_religion_by_class{};
    Id same_religion = 0;

    [[nodiscard]] bool GetEnableWallAttackWholeGamePromotionClass(
        Id index, const initialization::GrantPlayer* units = nullptr) const;
    [[nodiscard]] bool GetEnableWallAttackWholeGameSameReligion() const;
    [[nodiscard]] bool GetEnableWallAttackWholeGameSameReligionPromotionClass(
        Hash type, const PromotionClasses& classes) const;
};

struct CityWalls {
    const found_city::Record& city;

    [[nodiscard]] bool GetPreventBypassOuterDefenses() const;
    [[nodiscard]] bool GetPreventMeleeAttackOuterDefenses() const;
};

struct District {
    const Site& site;
    TurnDistrict& damage;
    CityEndEffects& effects;
    Id defense_modifier_q8 = 0, garrison_reduction_percent = 0; // Base modifiers and garrison effect.
    PlotCoord location{-9999, -9999};
    bool free_cities = false, barbarian = false;
    const CityWalls* walls = nullptr;
    bool capture_removes_defenses = false, capture_removes_buildings = false;
    city_range_attack::District* strike = nullptr;

    [[nodiscard]] bool HasMaxDamage() const;
};

struct Targets {
    std::vector<Hash> plots{}, types{};
    bool any = false;
    void Publish(unit_operations::Results& out) &&;
};

enum class Step {
    propose, forget, propose_melee, create_relic, defeated, death_notice, forget_melee,
    multiplayer_notice, force_retreat, post_combat, weariness, stats, game_signal, player_signal,
    kill_points, attacker_defeated, attacker_death_notice,
    interceptor_defeated, interceptor_death_notice, interception, anti_air,
    interceptor_multiplayer_notice, anti_air_multiplayer_notice
};

struct RetreatRule {
    Hash unit;
    Id building = -1, improvement = -1; // Already resolved definition indices.
};

struct RetreatSites {
    const found_city::Player* cities = nullptr;
    std::vector<Id> improvement_plots{};
};

struct World {
    unit_sight::Manager& sight;
    Random& gameplay;
    combat::HealthEffects& health;
    movement::Reporter& reports;
    std::function<Actor&(const Unit&)> actor;
    std::function<const movement::Placement&(const Actor&)> placement;
    std::function<District&(const Site&)> district;
    // Resolved strength inputs, including any contributions of the active proposal.
    std::function<combat::MeleeContext(const Results&)> modifiers{};
    std::function<bool(Id, Id)> can_declare{};
    std::function<bool(Id, Hash)> banned{};
    std::function<PlotCoord(Actor&, bool)> find_retreat{};
    std::function<bool(const Results&)> capture_allowed{};
    std::function<Id(const Results&)> try_capture{};
    std::function<void(Id, Id, PlotCoord, Id)> joint_war_xp{};
    std::function<void(Step, const Results&)> effect{};

    // Layer IDs in map order. Empty for a single layer (the attacker's).
    std::vector<Id> layers{};
    const melee_operations::War* war = nullptr;
    const melee_operations::Conquest* conquest = nullptr;
    // Optional host override for a complete religious attack.
    std::function<bool(Actor&, PlotCoord, Type, bool*)> other_attack{};

    const melee_operations::ReligiousCombat* religious = nullptr;

    const diplomacy::DiplomaticRelations* relations = nullptr;
    unit_pillage::World* air_pillage = nullptr;

    PromotionClasses promotion_classes{};
    std::map<Id, PlayerWalls> wall_effects{};
    const FreeCitiesManager* free_cities = nullptr;
    const religion::GameReligion* religions = nullptr;
    const city_range_attack::Manager* strikes = nullptr;
    std::function<bool(Results&, Random*, bool)> generate_icbm{};
    std::function<void(const Results&)> resolve_icbm{};
    std::function<void(const Results&, Id member)> report_visibility{};
    std::function<void(const Results&)> report_combat{};

    combat::CombatProposals* proposals = nullptr;
    const great_people::GreatPeople* people = nullptr;
    city_transfer::World* territory = nullptr;
    std::map<Id, VictoryBonuses> victory{};
    const PlotDefense* plot_defense = nullptr;
    std::vector<RetreatRule> retreat_rules{};
    std::map<Id, RetreatSites> retreats{};

    stats::GameStats* game_stats = nullptr;

    // Ordered combat reports and game signal. UnitKilled can have no opposing unit.
    std::function<void(Hash event, const Actor& victim, const Actor& victor)> unit_defeated{};
    std::function<void(Id owner, Hash type, PlotCoord)> unit_notification{};
    std::function<void(const Actor& victim, const Actor* victor)> unit_killed{};

    static void Initialize(const std::function<void(Hash)>& register_log);
    [[nodiscard]] static bool IsEnemyOrZOC(Id player, PlotCoord, const movement::Placement&);
    [[nodiscard]] PlotCoord FindRetreatWhenKilledPlot(const Actor*, bool first_valid) const;
    bool TryForcedRetreat(Actor*, Actor*, const Results&, Hash report_id) const;

    static Type GetCombatTypeFromMembers(const Results&);
    static void SetCombatTypeFromMembers(Results*);

    [[nodiscard]] Hash GetDefenseType(const District&, const Actor&) const;
    [[nodiscard]] bool BypassSupport(const Actor*, Hash promotion_class) const;
    [[nodiscard]] bool MeleeSupport(const Actor*, Hash promotion_class) const;
    [[nodiscard]] bool TestAdjacentEnemyUnits(const District&, const Actor&,
                                             const std::function<bool(const Actor*)>&) const;
    [[nodiscard]] bool CanBypassOuterDefenses(const District&, const Actor&) const;
    [[nodiscard]] bool CanMeleeAttackOuterDefenses(const District&, const Actor&) const;

    [[nodiscard]] bool AreTeamsFriendly(const Actor&, Id target) const;
    [[nodiscard]] bool CanAttackPlot(const Actor*, const Map::Plot*) const;
    [[nodiscard]] bool CanAirPillage(const Actor&, Id incoming, PlotCoord) const;
    [[nodiscard]] bool TestAirAttackInto(const Actor&, PlotCoord) const;
    [[nodiscard]] bool TestAirAttackInto(const Actor&, Id x, Id y) const;
    [[nodiscard]] bool TestAirAttackInto(const Actor&, const Map::Plot*) const;
    [[nodiscard]] bool IsBetterAntiAirThan(const Unit*, const Unit*, const Unit*) const;
    [[nodiscard]] const Unit* GetBestAntiAir(const movement::Placement&, PlotCoord, const Unit* excluded,
                                            Id defender, Id attacker, const Unit*, Hash flags) const;
    void AddSupportMembers(Results*, Hash flags) const;
    bool AirAttackInto(Actor&, PlotCoord) const;
    bool AirAttackInto(Actor&, Id x, Id y) const;
    bool AirAttackInto(Actor&, const Map::Plot*) const;
    bool GenerateAirCombatResults(Results*, Random*) const;
    void GenerateAirUnitVsUnitCombatResults(Results&, Random*) const;
    void GenerateAirUnitVsDistrictCombatResults(Results&, Random*) const;
    void GenerateAirUnitVsLocationCombatResults(Results&, Random*) const;
    void SendUnitDeathNotification(const Results&, Slot victim, Slot victor) const;
    void ResolveInterceptorKilledByAttacker(const Results&) const;
    void ResolveAttackerKilledByInterceptor(const Results&) const;
    void ResolveNonFatalAttackerInterception(const Results&) const;
    void ResolveAttackerKilledByAntiAir(const Results&) const;
    void ResolveNonFatalAttackerAntiAir(const Results&) const;
    void ResolveAirCombat(const Results&) const;
    void ResolveAirUnitVsUnitCombat(const Results&) const;
    void ResolveAirUnitVsDistrictCombat(const Results&) const;
    void ResolveAirUnitVsLocationCombat(const Results&) const;

    void BindMoveTo(ops::MoveServices&) const;
    [[nodiscard]] const Unit* GetBestReligiousDefender(const movement::Placement&, movement::Occupants,
                                                      Id, Id, const Unit*, Hash) const;
    [[nodiscard]] const Unit* GetBestReligiousDefender(const movement::Placement&, PlotCoord,
                                                      Id, Id, const Unit*, Hash) const;
    [[nodiscard]] bool TestAttackInto(const Actor&, PlotCoord) const;
    [[nodiscard]] bool TestAttackInto(const Actor&, Id x, Id y) const;
    [[nodiscard]] bool TestAttackInto(const Actor&, const Map::Plot*) const;
    bool AttackInto(Actor&, PlotCoord, bool* teleported = nullptr) const;
    bool AttackInto(Actor&, Id x, Id y, bool* teleported = nullptr) const;
    bool AttackInto(Actor&, const Map::Plot*, bool* teleported = nullptr) const;
    void GenerateMeleeUnitVsUnitCombatResults(Results&, Random*) const;
    void GenerateMeleeUnitVsDistrictCombatResults(Results&, Random*) const;
    bool GenerateMeleeCombatResults(Results*, Random*) const;
    void ResolveMeleeCombat(const Results&) const;
    void ResolveMeleeUnitVsUnitCombat(const Results&) const;
    void ResolveMeleeUnitVsDistrictCombat(const Results&) const;
    bool GenerateReligiousCombatResults(Results*, Random*, bool execution = true) const;
    bool GenerateReligiousUnitVsUnitCombatResults(Results&, Random*, bool execution = true) const;
    void ResolveReligiousCombat(const Results&) const;
    void ResolveReligiousUnitVsUnitCombat(const Results&) const;
    void AwardPostCombatEffects(const Results&) const;

    [[nodiscard]] bool CanAttackPlayer(const Actor&, Id player, Id target) const;
    [[nodiscard]] bool CanAttackTarget(const Actor&, Id player, const Site*, Type) const;
    [[nodiscard]] bool CanAttackTarget(const Actor&, const Site&, Type) const;
    [[nodiscard]] bool CanAttackTarget(const Actor&, const Actor&, Type) const;
    [[nodiscard]] bool TestPriorityTargetAttackInto(const Actor&, PlotCoord) const;
    bool PriorityTargetAttackInto(Actor&, PlotCoord) const;
    [[nodiscard]] bool TestRangedAttackInto(const Actor&, PlotCoord) const;
    bool RangedAttackInto(Actor&, PlotCoord) const;
    bool RangedAttackInto(Actor&, Id x, Id y) const;
    bool RangedAttackInto(Actor&, const Map::Plot*) const;
    [[nodiscard]] Id CalculateDamage(const Results&, Hash defense, Random*) const;
    void GenerateRangedUnitVsUnitCombatResults(Results&, Random*) const;
    void GenerateBombardUnitVsUnitCombatResults(Results&, Random*) const;
    void GenerateRangedUnitVsDistrictCombatResults(Results&, Random*) const;
    void GenerateBombardUnitVsDistrictCombatResults(Results&, Random*) const;
    bool GenerateRangedCombatResults(Results*, Random*, bool execution = true) const;
    bool GenerateBombardCombatResults(Results*, Random*) const;
    bool GenerateCombatResults(Results&, Random*, bool execution = true) const;
    bool GenerateCombatResults(Type, Actor*, Actor*, Results&) const;
    bool GenerateCombatResults(Type, Actor*, District*, Results&) const;
    void ResolveRangedCombat(const Results&) const;
    void ResolveRangedUnitVsUnitCombat(const Results&) const;
    void ResolveRangedUnitVsDistrictCombat(const Results&) const;
    void ResolveCombat(Results&) const;

private:
    void strengths(Results&, combat::MeleeContext) const;
    Id support_modifier(const Unit& defender, const Unit& attacker) const;
    void generate_support(Results&, Random*) const;
    void generate_air_strike(Results&, Type) const;
    void air_multiplayer_notice(const Results&, Slot recipient) const;
    void air_relic(const Results&, Slot victim) const;
    void air_defeat_event(const Results&, Slot victim, Slot victor) const;
    void resolve_support(const Results&, std::optional<Slot> attacker_loss) const;
    void pillage_location(const Results&, const Map::Plot&) const;
    const Unit* best_defender(const Actor&, PlotCoord, Hash flags = 1) const;
    const Unit* melee_defender(const Actor&, PlotCoord) const;
    Id melee_move_cost(Actor&, PlotCoord) const;
    void advance(const Results&, PlotCoord, bool captured) const;
    void generate_unit(Results&, Type, Random*) const;
    void generate_district(Results&, Type, Random*) const;
    void emit(Step, const Results&) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Combat::Manager
public:
    // XP2 declaration 0x28c9780
    static void Uninitialize();
    // XP2 declaration 0x28cca90
    static bool RangedAttackInto(GameCore::District::Instance * pkDistrict, int iX, int iY);
    // XP2 declaration 0x28ccac0
    static bool RangedAttackInto(GameCore::District::Instance * pkDistrict, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x28cd070
    static bool TestRangedAttackInto(const GameCore::Unit::Instance * pkUnit, int iX, int iY);
    // XP2 declaration 0x28cd0a0
    static bool TestRangedAttackInto(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x28cd0e0
    static bool TestRangedAttackInto(const GameCore::District::Instance * pkDistrict, int iX, int iY);
    // XP2 declaration 0x28cd110
    static bool TestRangedAttackInto(const GameCore::District::Instance * pkDistrict, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x28ce400
    static bool WMDStrikeInto(GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kLocation, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28ce960
    static bool WMDStrikeInto(GameCore::Unit::Instance * pkUnit, int iX, int iY, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28ce990
    static bool WMDStrikeInto(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28ce4f0
    static bool WMDStrikeInto(GameCore::District::Instance * pkDistrict, const GameCore::PlotCoord & kSourceLocation, const GameCore::PlotCoord & kTargetLocation, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28ce5f0
    static GameCore::Unit::Instance * GetBestAntiAir(const GameCore::PlotCoord & kLocation, const GameCore::Unit::Instance * pkDefender, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, const GameCore::District::Instance * pkAttacker, uint uiOptions);
    // XP2 declaration 0x28cedf0
    static bool HasReligiousDefender(const GameCore::Map::ComponentIDFixedVector & kPlotUnits, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, uint uiOptions);
    // XP2 declaration 0x28cf0e0
    static GameCore::District::Instance * GetDefensibleDistrict(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28cea90
    static bool IsEnemyAt(const GameCore::Unit::Instance * pkUnit, int iX, int iY);
    // XP2 declaration 0x28ceac0
    static bool IsEnemyAt(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot);
protected:
    // XP2 declaration 0x28cf370
    static bool GenerateICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d4a40
    static bool GenerateUnitICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d4d70
    static bool GenerateCityICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d5660
    static void ResolveICBMCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28dd7e0
    static void ResolveUnitICBMCombat(const GameCore::Combat::Results & kResults, uint uiPArentEventID);
    // XP2 declaration 0x28dd980
    static void ResolveDistrictICBMCombat(const GameCore::Combat::Results & kResults, uint uiPArentEventID);
    // XP2 declaration 0x28dc990
    static bool DetonateWMD(GameCore::PlayerTypes eAttackingPlayer, GameCore::WMDTypes eWMD, const GameCore::PlotCoord & kLocation);
#endif // XP2 scaffold
};

[[nodiscard]] Type GetCombatType(const Unit*, const Unit*);
[[nodiscard]] Type GetCombatType(const Unit*, const Site*);
[[nodiscard]] bool CanCapture(const Actor&, const District&);
[[nodiscard]] bool CanAttackDomain(const Unit&, Id domain);
[[nodiscard]] bool CanFightWhileEmbarked(const Unit&, Type);
[[nodiscard]] Id CalculateExperienceEarned(const Results&, bool attacking, bool kill);
void ChangeDamage(District*, Id delta, Hash defense, Id owner, Id turn);

[[nodiscard]] bool CanBypassCombatUnits(const Unit&);
void SetBypassCombatUnits(Unit&, bool);
[[nodiscard]] bool CanFightWhileEmbarked(const Unit&);
void SetFightWhileEmbarked(Unit&, bool);

struct AdjustUnitBypassCombatUnit {
    Id enabled = 0;
    bool Initialize(std::optional<bool> bypass);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBypassCombatUnit
public:
    // XP2 declaration 0x2432c60
    virtual ~AdjustUnitBypassCombatUnit();  // virtual slot 0
    // XP2 declaration 0x24b2160
    AdjustUnitBypassCombatUnit();
    // XP2 declaration 0x2355950
    static const char * GetTypeName();
    // XP2 declaration 0x2355960
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitFightWhileEmbarked {
    Id enabled = 0;
    bool Initialize(std::optional<bool> can_fight);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFightWhileEmbarked
public:
    // XP2 declaration 0x2438590
    virtual ~AdjustUnitFightWhileEmbarked();  // virtual slot 0
    // XP2 declaration 0x2612de0
    AdjustUnitFightWhileEmbarked();
    // XP2 declaration 0x23d7e50
    static const char * GetTypeName();
    // XP2 declaration 0x23d7e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AirAttack final : ops::BaseHandler {
    World& world;
    explicit AirAttack(World&);
    static std::unique_ptr<AirAttack> Create(World&);
    static bool Register(Registry&, World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static bool MakeRequest(const Registry&, PlotCoord, ops::Request&);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    void VisitNeighbor(const Actor&, PlotCoord origin, Id range, const Map::Plot&, Targets&) const;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool,
                  unit_operations::Results*) const override;
    bool CanStart(const ops::Manager&, const ops::Operation&, bool visible_only, Targets*) const;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::AirAttack
public:
    // XP2 declaration 0x2d95630
    virtual ~AirAttack();  // virtual slot 0
    // XP2 declaration 0x2d956e0
    virtual c6::ranged_operations::AirAttack::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2d956f0  stock game-access
    virtual const c6::ranged_operations::AirAttack::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
#endif // XP2 scaffold
};

struct RangeAttack final : ops::BaseHandler {
    World& world;
    explicit RangeAttack(World&);
    static std::unique_ptr<RangeAttack> Create(World&);
    static bool Register(Registry&, World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static bool MakeRequest(const Registry&, PlotCoord, ops::Request&);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    bool HasNecessaryVisionOfPlot(const Actor&, PlotCoord, PlotCoord, Id range, bool indirect) const;
    void VisitRing(const Actor&, const Map::Plot*, Targets&) const;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool,
                  unit_operations::Results*) const override;
    bool CanStart(const ops::Manager&, const ops::Operation&, bool visible_only, Targets* out) const;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::RangeAttack
public:
    // XP2 declaration 0x2da77e0
    virtual ~RangeAttack();  // virtual slot 0
    // XP2 declaration 0x2da7800
    virtual c6::ranged_operations::RangeAttack::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2da7810  stock game-access
    virtual const c6::ranged_operations::RangeAttack::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
#endif // XP2 scaffold
};

} // namespace c6::ranged_operations
