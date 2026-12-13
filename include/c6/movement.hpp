#pragma once

#include "c6/geometry.hpp"
#include "c6/slot_order.hpp"
#include "c6/path_cache.hpp"

#include <array>
#include <cstdint>
#include <list>
#include <span>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

namespace c6::diplomacy { struct PlayerDiplomacy; }
namespace c6::visibility { struct Instance; }
namespace c6 { struct NotificationTarget; }
namespace c6::initialization { struct GrantPlayer; struct StartingGrants; }

namespace c6::movement {

struct Parameters {
    std::int32_t city_cost;
    std::int32_t river_cost;
    std::int32_t portal_cost;
    std::int32_t embark_cost;
};

struct Grid {
    std::int32_t width;
    std::int32_t height;
    bool wrap_x;
    bool wrap_y;

    [[nodiscard]] bool IsAdjacentPlotCoord(PlotCoord first, PlotCoord second) const;
};

struct Route {
    bool pillaged;
    bool bridged;
    std::optional<float> cost;
};

struct PlacementDistrict {
    std::int32_t owner = -1;
    std::int32_t base_defense_q8 = 0;
    bool defensible = false;
    bool city_center = false;
    bool max_damage = false;
    bool complete = false;
    bool pillaged = false;
};

struct ImprovementControl {
    std::optional<std::int32_t> center{}, adjacent{}; // 0x7d27db83, 0x8634aa0f
};

// A missing definition contributes no change. A missing district has no free-embark flag.
struct Plot {
    PlotCoord location{};
    bool city = false;
    bool water = false;
    bool has_city_attributes = false;
    bool city_domain_valid = false;
    bool district_complete = false;
    std::optional<bool> district_free_embark;
    std::optional<std::int32_t> terrain_cost;
    std::optional<std::int32_t> feature_change;
    std::optional<std::int32_t> improvement_change;
    std::optional<Route> route;

    std::int32_t terrain = -1, owner = -1, city_owner = -1, district_type = -1;
    bool impassable = false, mountain = false;
    std::optional<bool> terrain_shallow{};
    std::int8_t cliffs = 0;
    std::int16_t city_domains = 0;
    std::optional<PlacementDistrict> district{};
    std::int8_t river_crossings = 0;
    std::int32_t improvement = -1, improvement_owner = -1;
    bool improvement_pillaged = false;

    [[nodiscard]] bool IsShallowWater() const;
    [[nodiscard]] bool IsCliffCrossing(std::int32_t direction) const;
    [[nodiscard]] static std::int32_t GetDomainMask(std::int32_t domain);
    [[nodiscard]] bool IsDomainMaskValid(std::int32_t mask) const;
    [[nodiscard]] bool IsDomainValid(std::int32_t domain) const;
    [[nodiscard]] std::int32_t GetMovementCost(std::int32_t city_cost) const;
};

struct Ignores {
    bool terrain;
    bool feature;
    bool rivers;
    bool shores;

    bool operator==(const Ignores&) const = default;
};

struct Budget {
    std::int32_t base;
    std::int32_t maximum_q8;
    std::int32_t remaining_q8;
};

enum class ZoneOfControl : std::int32_t { query, clear, slowed };

struct Formation;

struct Values {
    Values();
    Values(const Formation*, const Plot* from, const Plot* to, std::int32_t base,
           std::int32_t maximum_q8, std::int32_t remaining_q8, std::int32_t exit_moves_q8,
           ZoneOfControl);

    const Formation* formation = nullptr;
    const Plot* from = nullptr;
    const Plot* to = nullptr;
    std::int32_t base_q8 = 0;
    std::int32_t maximum_q8 = 0;
    std::int32_t remaining_q8 = 0;
    std::int32_t exit_moves_q8 = 0;
    ZoneOfControl selector = ZoneOfControl::query;
    std::int32_t hard_minimum_q8 = 0;
    std::int32_t soft_maximum_q8 = 0x7fffff00;
    std::int32_t regular_q8 = 0;
    std::int32_t to_plot_exit_q8 = 0;

    void ChangeRegularCost(std::int32_t delta_q8);
    void ChangeToPlotExitCost(std::int32_t delta_q8);
    void UpdateHardMinimumCost(std::int32_t cost_q8);
    void UpdateSoftMaximumCost(std::int32_t cost_q8);
    [[nodiscard]] std::int32_t GetFinalCost() const;
    [[nodiscard]] std::int32_t GetToPlotExitCost() const;
    bool operator==(const Values&) const = default;
};

// One directed edge. Spatial queries and definition lookups are supplied by the caller.
struct Step {
    Parameters parameters;
    Grid grid;
    Plot from;
    Plot to;
    Ignores ignore;
    bool can_embark;
    bool river_in_direction;
    bool portal_has_exit;
    Budget moves;
    const Formation* formation = nullptr;

    // Query objects borrow this edge's plots and copy its budget.
    [[nodiscard]] Values CostValues(std::int32_t exit_moves_q8, ZoneOfControl) const &;

    [[nodiscard]] bool IsRiverCrossing() const;
    [[nodiscard]] bool IsBridgeBetweenPlots() const;
    void ToPlotCity(Values&) const;
    void ToPlotTerrain(Values&) const;
    void ToPlotFeature(Values&) const;
    void ToPlotImprovement(Values&) const;
    void AlongRoute(Values&) const;
    void CrossingRiver(Values&) const;
    void CrossingPortal(Values&) const;
    void Embarking(Values&) const;
    void Disembarking(Values&) const;
    void ApplyMovementRules(Values&) const;
    [[nodiscard]] std::int32_t MovementCostNoZOC() const;
    [[nodiscard]] std::int32_t MovementCost(bool slowed_by_zoc, std::uint32_t flags = 0) const;
    [[nodiscard]] std::int32_t MovementCost(Values&, bool slowed_by_zoc,
        std::uint32_t flags = 0) const;

private:
    void CrossShore(Values&) const;

#if 0 // XP2 scaffold
// GameCore::Rules::Movement::Instance
public:
    // XP2 declaration 0x2beefe0
    virtual ~Step();  // virtual slot 0
    // XP2 declaration 0x2becea0
    Step();
    // XP2 declaration 0x2bece70
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bece90
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bef000
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2becf10
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2beced0
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2becee0
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
    // XP2 declaration 0x2bed340
    bool IsInEnemyZOC(GameCore::PlayerTypes ePlayer, GameCore::DomainTypes eDomain, GameCore::ReligionTypes eReligion, GameCore::LayeredPlotCoord kLocation, GameCore::PlotCoord kFinalDestinationLocation, bool bWillBeStacked);
#endif // XP2 scaffold
};

struct PackedCoord {
    std::uint16_t value;

    PackedCoord(std::uint32_t x, std::uint32_t y);
    [[nodiscard]] std::int32_t GetX() const;
    [[nodiscard]] std::int32_t GetY() const;
    [[nodiscard]] PlotCoord GetCoord() const;
    bool operator==(const PackedCoord&) const = default;

#if 0 // XP2 scaffold
// GameCore::Pathfinder::PackedCoord
public:
    // No separate body
    PackedCoord();
#endif // XP2 scaffold
};

// One pathfinder search owns the nodes. Parent links and the last edge's
// identities must stay valid for the duration of the search.
struct PathNode {
    std::int16_t x, y;
    const PathNode* parent = nullptr;
    std::int32_t remaining_q8 = 0;
    std::int32_t turn = 0;
    std::int32_t exit_q8 = 0;

    struct Cache {
        bool initialized = false;
        bool visible = false;
        bool mountain = false;
        bool impassable = false;  // excludes mountains
        bool water = false;
        bool remembered_water = false;
        bool valid_location = false;
        bool valid_stop = false;
        bool revealed = false;
        bool foreign_city = false;
        bool enemy_city = false;
        bool foreign_district = false;
        bool enemy_district = false;
        bool enemy_unit = false;
        bool enemy_obstructs = false;
        bool full = false;
        bool feature_blocks = false;
        std::uint16_t friendly = 0;

        void SetNumFriendlyUnitsOfType(std::uint32_t);
        [[nodiscard]] std::uint32_t GetNumFriendlyUnitsOfType() const;
    } cache{};

    enum class Status : std::int16_t { unseen = -1, open, closed };
    Status status = Status::unseen;
    std::int32_t total_q8 = 0, known_q8 = 0, heuristic = 0;
    std::vector<PackedCoord> children{};

    [[nodiscard]] static PathNode WorkingNode();

    void Clear();
    void PushChild(const PathNode& child);
    [[nodiscard]] PlotCoord location() const { return {x, y}; }

#if 0 // XP2 scaffold
// GameCore::Pathfinder::WorkingNode
public:
    // XP2 declaration 0x2a545d0
    ~PathNode();
#endif // XP2 scaffold
};

struct PathPreview {
    const PathNode* parent = nullptr;
    const PathNode* child = nullptr;
    std::int32_t cost_q8 = 0;
    std::int32_t remaining_q8 = 0;
    std::int32_t exit_q8 = 0;
    std::int32_t turn = 0;

    bool operator==(const PathPreview&) const = default;
};

struct PathFeature {
    struct Movement {
        bool passthrough;
        bool destination;
    };
    std::optional<Movement> first_movement;
    std::int32_t danger;
};

struct PathOccupants {
    std::int32_t city_owner;  // -1 if absent
    std::optional<std::int32_t> defensible_district_owner;
    bool enemy_unit;
    bool enemy_obstructs;  // second output of HasVisibleEnemyUnit
};

// Bound to the formation, layer, map and final ZOC exception plot for one
// search. Supply every reached query. The edge's budget is set by the preview.
struct PathQueries {
    std::function<bool(PlotCoord)> visible, revealed, mountain, impassable, water;
    std::function<std::uint32_t(PlotCoord)> friendly_count;
    std::function<std::int32_t(PlotCoord, std::uint32_t)> placement;
    std::function<PathOccupants(PlotCoord)> occupants;
    std::function<std::optional<PathFeature>(PlotCoord)> feature;
    std::function<Step(PlotCoord, PlotCoord)> edge;
    std::function<bool(PlotCoord, PlotCoord)> slowed_by_zoc, renewal_zoc;
    std::function<bool(PlotCoord, PlotCoord)> can_embark;
    std::function<bool(PlotCoord, PlotCoord, bool)> can_disembark;
    std::function<std::int32_t(PlotCoord)> plot_owner, influence;
    std::function<bool(std::int32_t, std::int32_t)> at_war, open_borders_from;
    std::function<bool(std::int32_t)> enforces_borders;
    std::function<bool()> clans_active;
    std::function<std::int32_t(std::int32_t, std::int32_t)> bribe_turns;
    std::function<bool(PlotCoord)> hills, canyon;
    std::function<std::int32_t(PlotCoord)> adjacent_nonrevealed;
    std::function<std::span<const PlotCoord>(PlotCoord)> portal_exits;
    std::function<bool(std::uint32_t)> is_automated;
    std::function<std::int32_t(PlotCoord)> location_layer{};
    // When bound, the search uses the owner's live visibility instead of
    // the individually supplied visible, revealed and adjacent count queries.
    std::function<const visibility::Instance&(std::int32_t)> player_visibility{};
};

[[nodiscard]] std::uint32_t MoveOptionsToPlacementValidateOptions(std::uint32_t flags);

struct PathFormation;

[[nodiscard]] std::int32_t AddClamped(std::int32_t a, std::int32_t b, bool* overflow = nullptr);

struct PathSearch {
    Grid grid;
    PlotCoord origin, destination;
    std::uint32_t flags;
    std::int32_t owner, domain, tribe;
    bool human, automated, can_attack, includes_land, includes_naval;
    std::uint32_t unit_limit;
    std::int32_t starting_q8, maximum;
    PathQueries queries;
    PathPreview last{};
    bool abort = false;
    std::array<std::int32_t, 5> base_moves{};
    bool embarked = false, ignores_zoc = false;
    std::int32_t religion = -1, layer = -1;
    bool includes_air = false, includes_hover = false;
    const Formation* group = nullptr;
    const visibility::Instance* sight = nullptr;
    const Map* map = nullptr;
    std::optional<PlotCoord> formation_location{}, final_destination{};

    [[nodiscard]] PlotCoord FormationLocation() const { return formation_location.value_or(origin); }

    [[nodiscard]] std::int32_t GetOwner() const;
    [[nodiscard]] std::int32_t GetDomainType() const;
    [[nodiscard]] std::int32_t GetReligion() const;
    [[nodiscard]] bool IgnoresZOC() const;
    [[nodiscard]] std::int32_t GetLastMovementTurns() const;
    [[nodiscard]] std::int32_t GetLastMovementRemaining() const;
    [[nodiscard]] std::int32_t GetLastMovementExitCost() const;
    [[nodiscard]] std::int32_t GetLastMovementCost() const;
    [[nodiscard]] const visibility::Instance* GetPlayerVisibility() const;
    [[nodiscard]] std::int32_t GetStartingMovementRemaining() const;
    [[nodiscard]] std::optional<PlotCoord> GetFinalDestination() const;
    [[nodiscard]] std::int32_t GetBaseMoves(std::int32_t for_domain) const;
    [[nodiscard]] std::int32_t GetMaxMoves() const;
    [[nodiscard]] bool IncludesLandUnit() const;
    [[nodiscard]] bool IncludesNavalUnit() const;
    [[nodiscard]] bool IncludesAirUnit() const;
    [[nodiscard]] bool IncludesHoverUnit() const;
    [[nodiscard]] bool IsHuman() const;
    [[nodiscard]] bool IsAutomated() const;
    [[nodiscard]] bool IsEmbarked() const;
    [[nodiscard]] bool CanAttack() const;
    [[nodiscard]] std::int32_t GetBarbarianTribeIndex() const;
    void PathInitialize(const PathFormation&);
    void PathUninitialize() const;
    [[nodiscard]] std::int32_t PathCost(const PathNode& parent, const PathNode& child);
    [[nodiscard]] std::int32_t PathNodeExtraChildrenCount(const PathNode&) const;
    bool PathNodeGetExtraChildren(const PathNode&, std::int32_t index, PlotCoord& result) const;

    [[nodiscard]] bool PathDest(PlotCoord) const;
    [[nodiscard]] bool PathDestValid(PlotCoord, bool has_formation) const;
    [[nodiscard]] std::int32_t PathHeuristic(PlotCoord from, PlotCoord to,
        std::int32_t edge_q8) const;
    void PathNodeInitializeCache(const PathNode* parent, PathNode& child) const;
    void CalculateMovementPoints(const PathNode* parent, const PathNode& child);
    bool PathAdd(const PathNode* parent, PathNode& child, std::int32_t event);
    [[nodiscard]] bool PathValid(const PathNode* parent, PathNode& child);

#if 0 // XP2 scaffold
// GameCore::Formation::UnitPathCacheData
public:
    // No separate body
    uint GetUnitPlotLimit() const;
    // No separate body
    const GameCore::PlotCoord & GetStartLocation() const;
#endif // XP2 scaffold
};

enum class Territory { none, friendly, neutral, enemy };

// Resolved start-of-move inputs. All bonuses here are in whole points.
struct MovementModifiers {
    std::int32_t embarked_base = 0;
    std::int32_t embarked_bonus = 0;
    std::int32_t extra_moves = 0;
    std::int32_t diplomatic_bonus = 0;
    std::int32_t clear_terrain_bonus = 0;
    std::int32_t friendly_bonus = 0;
    std::int32_t enemy_bonus = 0;
    std::optional<std::int32_t> plot_cost;
    Territory territory = Territory::none;
    std::int32_t jump_range = 0;
    bool can_paradrop = false;
    std::int32_t direct_loyalty_damage = 0;

    const diplomacy::PlayerDiplomacy* diplomacy = nullptr;
    void ChangeExtraMoves(std::int32_t delta);
    void ChangeClearTerrainStartMovement(std::int32_t delta);
    void ChangeFriendlyTerritoryStartMovement(std::int32_t delta);
    void ChangeEnemyTerritoryStartMovement(std::int32_t delta);
    [[nodiscard]] std::int32_t GetExtraMoves() const;
    [[nodiscard]] std::int32_t GetClearTerrainStartMovement() const;
    [[nodiscard]] std::int32_t GetFriendlyTerritoryStartMovement() const;
    [[nodiscard]] std::int32_t GetEnemyTerritoryStartMovement() const;

    void ChangeDirectLoyaltyDamage(std::int32_t delta, std::int32_t maximum = 30);
    [[nodiscard]] std::int32_t GetDirectLoyaltyDamage() const;

    void SetCanParadrop(bool);
    [[nodiscard]] bool CanParadrop() const;
    void SetJumpRange(std::int32_t);
    [[nodiscard]] std::int32_t GetJumpRange() const;

#if 0 // XP2 scaffold
// GameCore::Unit::MovementModifiers
public:
    // XP2 declaration 0x2c2cac0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

using Id = std::uint32_t;

struct Unit {
    std::optional<Id> formation;
    std::int32_t remaining_q8 = 0;
    std::int32_t attacks_remaining = 1;
    std::int32_t base_attacks = 1;
    std::int32_t bonus_attacks = 0;
    std::uint32_t activity = 0;
    std::int32_t move_after_attacking = 0;
    bool can_heal_after_action = false;
    bool eligible_to_heal = false;
    bool needs_attention = false;

    std::optional<std::int32_t> base_moves;
    std::int32_t domain = -1;
    bool embarked = false;
    bool can_embark = false;
    bool fight_while_embarked = false;
    MovementModifiers modifiers{};

    bool escort_mobility = false;
    bool ignore_shores = false;
    bool ignore_rivers = false;
    std::vector<bool> invalid_terrain;
    std::vector<bool> ignore_terrain;
    std::vector<bool> ignore_feature;

    bool can_attack = false;
    bool ignores_zoc = false;
    std::optional<bool> can_capture;
    std::int32_t combat = 0;
    std::int32_t ranged_combat = 0;
    std::int32_t bombard_combat = 0;

    std::int32_t type = -1, owner = -1, original_owner = -1, layer = 0, tribe = -1;
    std::int32_t formation_class = -1, religion = -1, religious_strength = 0;
    bool hidden_visibility = false, bypass_combat = false;
    bool ignore_cliffs = false, enter_foreign = false;
    std::optional<std::int32_t> movement_plot{}; // Dynamic property 0xa281ca07
    bool ignore_terrain_cost = false;
    // Roster units borrow the owner's live embark modifier. Standalone units
    // use the resolved bonus in MovementModifiers.
    const initialization::GrantPlayer* movement_owner = nullptr;
    bool immobile = false;

    [[nodiscard]] std::int32_t GetDomain() const;
    [[nodiscard]] bool IsEmbarked() const;
    // The movement flags and bonus attack count live on this shared unit.
    [[nodiscard]] const MovementModifiers& GetMovementModifiers() const;
    void ResetMovementModifiers();
    void SetIgnoreTerrain(std::int32_t index, bool value);
    void SetIgnoreFeature(std::int32_t index, bool value);
    void RemoveInvalidTerrain(std::int32_t index);
    void SetIgnoreZOC(bool value);
    [[nodiscard]] bool IgnoresZOC() const;
    void SetCanMoveAfterAttacking(std::int32_t delta);
    void SetEnterForeignLands(bool);
    void SetEscortMobility(bool);
    void SetIgnoreRivers(bool);
    void SetIgnoreCliffs(bool);
    void SetIgnoreShores(bool);
    [[nodiscard]] bool IsEnterForeignLands() const;
    [[nodiscard]] bool CanIgnoreRivers() const;
    [[nodiscard]] bool CanIgnoreCliffs() const;
    [[nodiscard]] bool CanIgnoreShores() const;
    [[nodiscard]] bool HasEscortMobility() const;
    void ChangeBonusAttacks(std::int32_t delta);
    [[nodiscard]] std::int32_t GetBonusAttacks() const;
    [[nodiscard]] bool GetIgnoreTerrainCost() const;
    [[nodiscard]] std::int32_t GetOriginalOwner() const;
    void SetOriginalOwner(std::int32_t);
    [[nodiscard]] std::vector<std::int32_t> GetInvalidTerrains() const;
    [[nodiscard]] bool GetInvalidTerrain(std::int32_t index) const;
    [[nodiscard]] bool IsCargo() const;
    // Linux XP2 RVA 0x2b5cb10
    [[nodiscard]] bool NeedsAttention() const noexcept { return needs_attention; }
    void SetNeedsAttention(bool value);
    [[nodiscard]] bool GetIgnoreTerrain(std::int32_t index) const;
    [[nodiscard]] bool GetIgnoreFeature(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetBaseMoves(std::int32_t requested_domain = -1) const;
    [[nodiscard]] std::int32_t GetMaxMoves() const;
    [[nodiscard]] std::int32_t GetMovesRemaining() const;
    [[nodiscard]] std::int32_t GetMovementMovesRemaining() const;
    [[nodiscard]] bool CanMove() const;
    [[nodiscard]] bool HasMoved() const;
    [[nodiscard]] std::int32_t GetMaxNumAttacks() const;
    [[nodiscard]] bool IsEligibleToHeal() const;
    [[nodiscard]] std::int32_t GetAttacksRemaining() const;
    [[nodiscard]] bool HasAttacked() const;
    [[nodiscard]] bool MovementDisabledThisTurn() const;
};

using Units = std::map<Id, Unit>;

struct UnitDefinition {
    std::string type{};
    std::uint32_t domain_hash = 0, formation_class_hash = 0;
    bool trader = false, spy = false, team_visibility = false;
    std::int32_t combat = 0, range = 0;
};

// The formation overload forwards a fresh filter copy to each unit query.
using PlacementFilter = std::function<bool(const Plot*, const Unit*, const UnitDefinition*)>;
using UnitPlacement = std::function<std::int32_t(const Unit&, const PlotCoord&, std::uint32_t,
    PlotCoord*, std::int32_t, PlacementFilter)>;

struct Formation {
    Formation();
    explicit Formation(std::vector<Id> initial) : members(std::move(initial)) {}
    std::vector<Id> members;
    std::int32_t remaining_q8 = 0;
    bool has_moved = false;
    bool moved_into_zoc = false;
    std::int32_t domain = 0;
    bool embarked = false;
    bool can_embark = false;
    bool can_attack = false;
    bool ignores_zoc = false;
    bool includes_ranged = false;
    bool can_capture = false;

    skip_turn::PathCache cache{};
    bool evaluating = false;
    Id id = UINT32_MAX;
    std::int32_t owner = 0;
    PlotCoord location = PlotCoord::Default();
    std::optional<std::uint64_t> archive_id{};

    void Initialize(std::int32_t player);
    [[nodiscard]] Id GetID() const;
    [[nodiscard]] std::int32_t GetOwner() const;
    [[nodiscard]] NotificationTarget GetComponentID() const;
    [[nodiscard]] std::optional<std::uint64_t>& GetAutoArchive();
    void PostAutoArchiveCreate(initialization::StartingGrants&);
    [[nodiscard]] const PlotCoord& GetLocation() const;
    [[nodiscard]] const std::vector<Id>& GetUnits() const;
    [[nodiscard]] std::int32_t GetBarbarianTribeIndex(initialization::StartingGrants&) const;
    [[nodiscard]] bool CanEmbark() const;
    [[nodiscard]] bool IncludesUnitOfClass(initialization::StartingGrants&, std::int32_t) const;
    [[nodiscard]] bool IncludesRangedCombatUnits() const;
    [[nodiscard]] bool IncludesReligiousCombatUnits(initialization::StartingGrants&) const;
    [[nodiscard]] std::uint32_t GetUnits(const Units&, std::vector<const Unit*>& out) const;
    [[nodiscard]] std::int32_t GetReligionType(const Units&) const;
    [[nodiscard]] std::int32_t GetDomain() const;
    [[nodiscard]] bool IgnoresZOC() const;
    [[nodiscard]] bool GetIgnoreCost(const Units&) const;
    [[nodiscard]] bool GetIgnoreCliffs(const Units&) const;
    [[nodiscard]] bool IncludesUnitOfDomain(const Units&, std::int32_t domain) const;
    [[nodiscard]] bool HasMoved() const;
    [[nodiscard]] bool HasMovedIntoZOC() const;
    [[nodiscard]] bool IsEmbarked() const;
    [[nodiscard]] bool CanAttack() const;
    [[nodiscard]] bool CanCapture() const;
    [[nodiscard]] std::int32_t GetFormationsMoves(const Units&,
        std::int32_t (Unit::*query)(std::int32_t) const, std::int32_t domain) const;
    [[nodiscard]] std::int32_t GetBaseMoves(const Units&, std::int32_t requested_domain = -1) const;
    [[nodiscard]] std::int32_t GetMaxMoves(const Units&) const;
    [[nodiscard]] std::int32_t GetMovesRemaining() const;
    [[nodiscard]] bool CanMove() const;
    [[nodiscard]] Ignores GetIgnores(const Units&, std::int32_t terrain,
        std::int32_t feature) const;
    [[nodiscard]] std::int32_t IsValidLocation(const Units& owner_units, const PlotCoord& location,
        std::uint32_t options, PlotCoord* result, std::int32_t range, PlacementFilter filter,
        const UnitPlacement& validate) const;
    void SetHasMoved(Units&, bool value);

#if 0 // XP2 scaffold
// GameCore::Formation::Instance
public:
    // XP2 declaration 0x293bdf0
    ~Formation();
    // No separate body
    GameCore::LayeredPlotCoord GetLayeredLocation() const;
#endif // XP2 scaffold
};

struct PathFormation {
    const Formation* formation;
    const Units& units;
    std::int32_t owner, tribe;
    bool human;
    std::uint32_t unit_limit;
    // GeneratePathTo supplies the formation location as the start. A direct
    // finder request can start elsewhere.
    std::optional<PlotCoord> location{};
};

// Alternate delegates for the shared Instance search. With no delegates the
// two-layer formation callbacks and partial movement nodes remain enabled.
struct PathCallbacks {
    virtual ~PathCallbacks() = default;
    // Defaults represent absent delegates. In particular the two udFunc
    // dispatchers return one whole point for a missing cost or predicate.
    virtual void PathInitialize() {}
    virtual void PathUninitialize() {}
    virtual bool PathNodeAdd(PathNode&, std::int32_t) { return true; }
    virtual bool PathValid(PathNode*, PathNode&) { return true; }
    virtual std::int32_t PathCost(PathNode&, PathNode&) { return 256; }
    virtual bool PathAdd(PathNode*, PathNode&, std::int32_t) { return true; }
    virtual bool PathDest(PlotCoord) const { return false; }
    virtual bool PathDestValid(PlotCoord) const { return true; }
    virtual std::int32_t PathNodeExtraChildrenCount(const PathNode&) const { return 0; }
    virtual bool PathNodeGetExtraChildren(const PathNode&, std::int32_t, PlotCoord&) const {
        return false;
    }
};

struct TwoLayer;

// Formation callbacks borrow PathFormation during initialization. Other
// delegates receive the current data pointer, also used for reuse checks.
struct PathDelegates {
    using Destination = std::function<std::int32_t(PlotCoord, const void*, TwoLayer&)>;
    using Heuristic = std::function<std::int32_t(const PathSearch&, PlotCoord, PlotCoord, std::int32_t)>;
    using Node = std::function<std::int32_t(PathNode*, PathNode&, std::int32_t, const void*, TwoLayer&)>;
    using Cost = std::function<std::int32_t(PathNode&, PathNode&, std::int32_t, const void*, TwoLayer&)>;
    using Initializer = std::function<void(const void*, const PathFormation*, TwoLayer&)>;

    Destination is_path_dest, dest_valid;
    Heuristic heuristic;
    Cost edge_cost;
    Node valid, notify_child, notify_list;
    std::function<std::int32_t(const PathNode&, TwoLayer&)> extra_count;
    std::function<bool(const PathNode&, std::int32_t, PlotCoord&, TwoLayer&)> extra_child;
    Initializer initialize;
    std::function<void(TwoLayer&)> uninitialize;
};

PathDelegates BindCallbacks(PathCallbacks&);

struct InitializationParameters {
    Grid grid{};
    PathDelegates delegates{};
    const void* data = nullptr;

    InitializationParameters();
    explicit InitializationParameters(const Map&);
};

// The node arrays own every link, including the chain borrowed by CopyPath.
// Configure queries for the active formation, layer and final destination.
struct TwoLayer : PathDelegates {
    struct Execution {
        bool app_thread;
        bool core_executing;
    };

    TwoLayer();
    explicit TwoLayer(Grid grid, Execution execution, PathCallbacks* delegates = nullptr);
    TwoLayer(const TwoLayer&) = delete;
    TwoLayer& operator=(const TwoLayer&) = delete;
    Execution execution{};
    PathSearch path{};
    PathNode* last_node = nullptr;
    bool reset_on_data_change = false;
    bool force_reset = false;
    void* scratch1 = nullptr;
    void* scratch2 = nullptr;

    [[nodiscard]] std::int32_t GetWidth() const;
    [[nodiscard]] std::int32_t GetHeight() const;
    void SetWrap(bool x, bool y);
    void ForceReset();
    void SetScratchPointer1(void*);
    void SetScratchPointer2(void*);
    void SetData(const void*);
    void SetAbort(bool);
    [[nodiscard]] void* GetScratchPointer1();
    [[nodiscard]] PathSearch& GetScratchBuffer();
    [[nodiscard]] PathNode* GetLastNode();
    [[nodiscard]] const Map::Plot* GetPathEndTurnPlot() const;
    [[nodiscard]] std::uint32_t GetInfo() const;
    [[nodiscard]] std::int32_t GetStartX() const;
    [[nodiscard]] std::int32_t GetStartY() const;
    [[nodiscard]] std::int32_t GetDestX() const;
    [[nodiscard]] std::int32_t GetDestY() const;
    [[nodiscard]] bool IsWrapX() const;
    [[nodiscard]] bool IsWrapY() const;

    Destination SetIsPathDestDelegate(Destination);
    Destination SetDestValidDelegate(Destination);
    Node SetValidDelegate(Node);
    Node SetNotifyListDelegate(Node);
    Node SetNotifyChildDelegate(Node);
    Initializer GetInitializeDelegate() const;
    Initializer SetInitializeDelegate(Initializer);
    Heuristic SetHeuristicDelegate(Heuristic);
    [[nodiscard]] bool IsPathDest(PlotCoord);
    std::int32_t udFunc(const Node&, PathNode*, PathNode&, std::int32_t event);
    std::int32_t udFunc(const Cost&, PathNode&, PathNode&, std::int32_t event);

    void InitializeInstance(const InitializationParameters&);
    void UninitializeInstance();
    void Initialize(const InitializationParameters&);
    void Uninitialize();
    void GetLock();
    bool TryLock();
    void ReleaseLock();

    bool GeneratePath(const PathFormation&, PlotCoord from, PlotCoord to,
                      std::uint32_t flags, bool reuse);
    bool GenerateInstancePath(const PathFormation* input, PlotCoord from, PlotCoord to,
                              std::uint32_t flags, bool reuse);
    bool GenerateInstancePath(const PathFormation& input, PlotCoord from, PlotCoord to,
                              std::uint32_t flags, bool reuse) {
        return GenerateInstancePath(&input, from, to, flags, reuse);
    }
    [[nodiscard]] bool isValid(PlotCoord) const;
    [[nodiscard]] std::int32_t xRange(std::int32_t x) const;
    [[nodiscard]] std::int32_t yRange(std::int32_t y) const;
    PathNode& normal(PlotCoord);
    PathNode& GetPartialMoveNode(PlotCoord);
    bool PathNodeAdd(PathNode&, std::int32_t event);
    void AddToOpen(PathNode&);
    void UpdateOpenNode(PathNode&);
    PathNode* GetBest();
    void Push(PathNode&);
    PathNode* Pop();
    void UpdateParents(PathNode&);
    void LinkChild(PathNode& parent, PathNode& child);
    void CreateChildren(PathNode& parent);
    std::int32_t Step();

private:
    const void* data = nullptr;
    std::recursive_mutex lock;
    std::vector<PathNode> normal_nodes, partial_nodes;
    std::list<PathNode*> open;
    std::vector<PathNode*> closed, pending;

#if 0 // XP2 scaffold
// GameCore::Pathfinder::TwoLayer
public:
    // XP2 declaration 0x2a53e80
    // XP2 declaration 0x2a53ec0
    virtual ~TwoLayer();  // virtual slot 0
#endif // XP2 scaffold
};

// Occupancy for the bounded search is independent of the visibility cache.
// Include missing unit IDs with their owner and a null unit pointer.
struct SearchOccupant {
    std::int32_t owner;
    const Unit* unit;
};

struct ReachabilityQueries {
    std::function<const Plot*(PlotCoord)> plot;
    std::function<std::optional<std::int32_t>(std::int32_t)> district_hit_points;
    std::function<bool(PlotCoord)> is_unit;
    std::function<std::span<const SearchOccupant>(PlotCoord, std::int32_t)> units;
    std::function<bool(PlotCoord)> in_zoc;
};

struct PlotsOnly {
    std::vector<PlotCoord> positions{};
    bool require_moves = false;

    void Initialize(const Unit&, bool moves_required, std::int32_t turns);
    [[nodiscard]] bool GetsCombatInfo() const;
    void AddReachablePosition(PlotCoord, PlotCoord parent, std::uint32_t turn,
                              std::int32_t remaining_q8, bool combat);

#if 0 // XP2 scaffold
// GameCore::AI::Planning::PlotsOnly
public:
    // XP2 declaration 0x21b78b0
    PlotsOnly();
    // XP2 declaration 0x21b78c0
    ~PlotsOnly();
    // XP2 declaration 0x213cd30
    c6::movement::PlotsOnly::iterator begin();
    // No separate body
    c6::movement::PlotsOnly::const_iterator begin() const;
    // XP2 declaration 0x213cd40
    c6::movement::PlotsOnly::iterator end();
    // No separate body
    c6::movement::PlotsOnly::const_iterator end() const;
    // No separate body
    uint size() const;
#endif // XP2 scaffold
};

struct MovementPathFinder final : TwoLayer {
    MovementPathFinder();
    void Initialize(const InitializationParameters&);
    void Uninitialize();

    const Formation* formation = nullptr;
    std::uint32_t move_flags = 0;
    std::int32_t max_turns = 0, minimum_moves = 0;
    ReachabilityQueries reach{};

    [[nodiscard]] bool BreadthFirstPathDest(PlotCoord) const;
    [[nodiscard]] std::int32_t BreadthFirstPathHeuristic(PlotCoord, PlotCoord, std::int32_t) const;
    void CustomMovesRemainingPathInitialize(const PathFormation&);
    bool BreadthFirstPathValid(PathNode*, PathNode&);
    bool BreadthFirstPlanningPathNodeAdd(PathNode*, PathNode&, std::int32_t event);
    bool BreadthFirstPlanningChildNodeAdd(PathNode*, PathNode&, std::int32_t event);

#if 0 // XP2 scaffold
// GameCore::Formation::MovementPathFinder
public:
    // XP2 declaration 0x294b940
    // XP2 declaration 0x294b950
    virtual ~MovementPathFinder();  // virtual slot 0
#endif // XP2 scaffold
};

// A bound finder is borrowed until the pool changes.
struct Movement {
    // Linux XP2 RVA 0x2945f10
    explicit Movement(TwoLayer::Execution execution) : execution(execution) {}
    TwoLayer::Execution execution;
    const Map* map = nullptr;
    std::vector<std::unique_ptr<MovementPathFinder>> finders{};

    void SetMaxPathFinders(std::uint32_t);
    [[nodiscard]] std::uint32_t GetMaxPathFinders() const;
    void Initialize(const std::function<std::uint32_t(std::uint32_t, std::uint32_t)>& option);
    void Initialize(const Map&);
    void Uninitialize();
    MovementPathFinder* AcquirePathFinder();
    void BreadthFirstSearch(const PathFormation&, PlotCoord origin, PlotsOnly&,
                            bool full_moves, std::int32_t turns, std::uint32_t flags);

private:
    std::uint32_t maximum = 1;

#if 0 // XP2 scaffold
// GameCore::Formation::Movement
// Native 0x0: GameCore::Map::Instance * m_pkParent;
// Native 0x8: uint m_uiMaxPathFinders;
// Native 0x10: GameCore::Formation::Movement::PathFinderArray m_kPathFinders;
public:
    // XP2 declaration 0x2945f30
    ~Movement();
    // No separate body
    static int MoveTo(GameCore::Formation::Instance *, int, int, uint);
    // No separate body
    static int MoveTo(GameCore::Formation::Instance *, const GameCore::Map::Plot::Instance *, uint);
    // No separate body
    static int TestMoveTo(GameCore::Formation::Instance *, int, int, uint);
    // XP2 declaration 0x26b0db0
    static int TestMoveTo(GameCore::Pathfinder::ResultNodeArray & ouputPathList, const GameCore::Formation::Instance * pkFormation, const GameCore::PlotCoord kLocation, uint uiModifiers);
    // No separate body
    static int TestMoveTo(const GameCore::Formation::Instance *, int, int, uint);
    // No separate body
    static int TestMoveTo(const GameCore::Formation::Instance *, const GameCore::Map::Plot::Instance *, uint);
    // XP2 declaration 0x2142ae0
    static GameCore::Formation::Movement & GetInstance();
    // XP2 declaration 0x2949ce0
    int BreadthFirstPlanningPathNodeAdd<GameCore::AI::Planning::Instance>(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2949f10
    int BreadthFirstPlanningChildNodeAdd<GameCore::AI::Planning::Instance>(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2949050
    static bool ConsumesAllMoves(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, const GameCore::Map::Plot::Instance * pkFinalDestPlot);
    // XP2 declaration 0x2949840
    static bool CostsOnlyOne(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, const GameCore::Map::Plot::Instance * pkFinalDestPlot);
    // XP2 declaration 0x29498d0
    static void BreadthFirstSearch<GameCore::AI::Planning::Instance>(const GameCore::Formation::Instance * pkFormation, GameCore::AI::Planning::Instance & output, bool bResetMovement, int iNumTurns, uint uiModifiers);
#endif // XP2 scaffold
};

enum class EventType : std::uint32_t {
    unit_restored = 0x6e8a2f93,
    unit_moves = 0xc50d66d6,
    unit_exhausted = 0xe992f3cd,
    formation_moves = 0x3d75b3ed,
    formation_zoc = 0xc52231ab,
};

struct Event {
    EventType type;
    Id id;
    std::optional<std::int32_t> value;

    bool operator==(const Event&) const = default;
};

// Events are synchronous. A receiver can change movement and formation membership
// links, but must retain the objects and member lists being traversed.
struct Reporter {
    virtual ~Reporter() = default;
    virtual void Send(Event event) = 0;
};

// Component IDs retain their generation for reports. Iteration follows the
// recycled slot number, while Find ignores the generation.
class Formations : private std::map<Id, Formation, initialization::SlotOrder> {
    using List = std::map<Id, Formation, initialization::SlotOrder>;
public:
    Formations(std::int32_t player = -1);
    void Initialize(std::int32_t player);
    void Reset();
    void Uninitialize();
    Formation* CreateAt(Id id);
    [[nodiscard]] Id Capacity() const;
    void Clear();
    void Destroy();
    void Reserve(Id count);
    Formation* AddAt(Id id);
    void SetSlotID(Id slot, Id id);
    [[nodiscard]] const Formation* Find(Id id) const;
    [[nodiscard]] List::iterator Begin();
    [[nodiscard]] List::iterator End();
    using List::at;
    using List::operator[];
    using List::begin;
    using List::end;
    using List::contains;
    using List::find;
    using List::try_emplace;
    using List::erase;
    using List::size;
    using List::empty;

    std::int32_t owner;
    initialization::ComponentSlots slots{};

#if 0 // XP2 scaffold
// GameCore::Player::Formations
public:
    // XP2 declaration 0x2b04de0
    ~Formations();
    // No separate body
    RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::const_iterator Begin() const;
    // No separate body
    RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::const_iterator End() const;
    // No separate body
    const c6::movement::Formations::FormationList & GetList() const;
#endif // XP2 scaffold
};

// One owner's live units and formations, addressed by resolved component IDs.
struct Player {
    std::uint32_t civilization_level = 0;
    Units units;
    Formations formations;

    [[nodiscard]] const Formation* GetFormation(Id unit) const;
    [[nodiscard]] std::int32_t GetFormationMovesRemaining(Id unit) const;
    [[nodiscard]] std::int32_t GetFormationMaxMoves(Id unit) const;
    void UpdateAttributes(Id formation, Reporter&);
    void SyncMovesRemaining(Id formation, Reporter&);
    bool ChangeUnitMovesRemaining(Id unit, std::int32_t delta_q8, Reporter&);
    void ChangeFormationMovesRemaining(Id formation, std::int32_t delta_q8, Reporter&);
    void SetHasMovedIntoZOC(Id formation, bool moved, Reporter&);
    void RestoreUnitMovement(Id unit, Reporter&);
    // The manager restores members first. The formation method only refreshes group state.
    void RestoreFormationMovement(Id formation, Reporter&);
    void RestoreMovement(Id formation, Reporter&);
    void FinishUnitMoves(Id unit, Reporter&);
    void FinishFormationMoves(Id formation, Reporter&);
};

// XP2 stores these as three parallel reverse-triangular relation arrays.
struct Relations {
    std::int32_t player_count = 0;
    std::vector<std::int32_t> war_types{}, alliance_types{};
    std::vector<bool> permanent{};

    [[nodiscard]] bool IsAtWar(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool IsAllied(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool IsPermanentlyAllied(std::int32_t a, std::int32_t b) const;
};

struct EmbarkGrant {
    std::int32_t index;
    bool all;
    std::optional<std::string> unit_type;
};

struct PlacementPlayer {
    const Player* player = nullptr; // null GetValidPlayer result
    bool valid = false;             // Manager::IsValid
    bool alive = false;
    std::int32_t team = -1;
    bool visibility = false;
    bool enforces_borders = false;
    std::vector<bool> blocked_entry{};
    std::array<std::int32_t, 64> open_borders_from{};
    std::vector<std::int32_t> embark_passes{};
    std::function<bool(std::int32_t)> has_tech{}, has_civic{};

    const diplomacy::PlayerDiplomacy* diplomacy = nullptr;
    [[nodiscard]] bool enforces() const;
    [[nodiscard]] bool IsBlockedEntry(std::int32_t type) const;
    [[nodiscard]] bool HasEmbarkUnitPass(std::int32_t type) const;
};

using Occupants = std::span<const Unit* const>;

// Bound to one formation. Supply live locations, ordered occupancy by layer
// (including nulls), definition indices and current player state.
struct Placement {
    const Map& map;
    const Formation& formation;
    const Units& units;
    std::int32_t owner, layer;
    std::map<std::int32_t, UnitDefinition> definitions{};
    std::map<std::int32_t, PlacementPlayer> players{};
    Relations relations{};
    bool unlock_embarkation = false;
    std::vector<EmbarkGrant> technologies{}, civics{};
    std::function<const Plot&(PlotCoord)> plot{};
    std::function<PlotCoord(const Unit&)> location{};
    std::function<bool(const Unit&)> delayed_death{};
    std::function<Occupants(PlotCoord, std::int32_t)> occupants{};
    std::function<bool(std::int32_t, PlotCoord)> visible{}, hidden_visible{};
    bool clans_active = false;
    std::function<std::optional<std::int32_t>(std::int32_t, std::int32_t)> bribe_turns{};
    std::function<bool(std::int32_t)> clan_excludes{};
    std::function<const Plot*(const Unit&, PlotCoord, std::int32_t, bool, PlacementFilter)>
        find_alternate{};
    std::map<std::int32_t, ImprovementControl> improvements{};
    std::function<bool(const Unit&)> dead{}, zoc{};
    // Optional live lookup for the first member. Otherwise use the resolved layer.
    std::function<std::int32_t(std::int32_t, Id, PlotCoord)> unit_layer{};
    std::uint32_t plot_unit_limit = 1;

    [[nodiscard]] std::int32_t GetLocationLayer(PlotCoord formation_location) const;
    [[nodiscard]] bool ExertsZOC(const Unit&) const;
    void CheckImprovementZOC(bool& found, std::int32_t player, PlotCoord center, PlotCoord pos) const;
    [[nodiscard]] bool IsInEnemyZOC(std::int32_t player, std::int32_t domain, std::int32_t religion,
        PlotCoord to, std::int32_t layer_id, std::optional<PlotCoord> exception, bool full) const;
    [[nodiscard]] bool IsSlowedByZOC(PlotCoord formation_location, PlotCoord to,
        std::optional<PlotCoord> exception) const;
    [[nodiscard]] bool IsSlowedByZOC(PlotCoord to, std::optional<PlotCoord> exception,
        const PathSearch&) const;
    [[nodiscard]] bool IsAtWarWith(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool HasOpenBordersFrom(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool AreOnSameTeam(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool CanEmbark(std::int32_t player, std::int32_t type) const;
    [[nodiscard]] bool CanEmbark(const Unit&) const;
    [[nodiscard]] bool AreTheSameType(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool AreUnitsOfSameType(const Unit&, const Unit&, bool) const;
    [[nodiscard]] static bool CanShareLocation(const Unit*, const Unit*) noexcept;
    [[nodiscard]] static std::int32_t Validate(const Unit*, bool) noexcept;
    [[nodiscard]] static std::int32_t ValidateRange(const Unit*, std::int32_t, bool) noexcept;
    [[nodiscard]] bool AreRivalUnits(const Unit&, const Unit&) const;
    [[nodiscard]] std::uint32_t GetFriendlyUnitsOfTypeCount(const Unit&, Occupants, bool) const;
    [[nodiscard]] std::uint32_t GetFriendlyUnitsOfTypeCount(Occupants, bool) const;
    [[nodiscard]] std::uint32_t GetVisibleOpposingUnits(std::int32_t player, Occupants,
        std::vector<const Unit*>& result) const;
    [[nodiscard]] std::uint32_t GetVisibleOpposingUnits(std::int32_t player, std::span<Unit* const>,
        std::vector<Unit*>& result) const;
    [[nodiscard]] bool HasVisibleEnemyUnit(std::int32_t player, Occupants) const;
    [[nodiscard]] bool HasVisibleEnemyUnit(std::int32_t player, Occupants, bool* obstructs) const;
    [[nodiscard]] bool HasEnemyUnit(std::int32_t player, Occupants) const;
    [[nodiscard]] bool HasRivalUnit(const Formation&, Occupants) const;
    [[nodiscard]] bool HasVisibleEnemyUnit(const Formation*, Occupants) const;
    [[nodiscard]] bool HasEnemyUnit(std::int32_t player, Occupants, bool* obstructs) const;
    [[nodiscard]] bool HasRivalUnit(const Formation&, Occupants, bool* obstructs) const;
    [[nodiscard]] bool HasVisibleEnemyUnit(const Formation*, Occupants, bool* obstructs) const;

    [[nodiscard]] bool IsUnitVisible(std::int32_t player, const Unit*, std::uint32_t flags) const;
    [[nodiscard]] const Unit* GetBestDefender(PlotCoord, std::int32_t defender_owner,
        std::int32_t attacker_owner, const Unit* attacker, std::uint32_t flags) const;
    [[nodiscard]] const PlacementDistrict* GetEnemyDistrict(PlotCoord, std::int32_t player) const;
    [[nodiscard]] bool IsEnemyAt(const Unit&, PlotCoord) const;
    [[nodiscard]] bool IsEnemyCity(PlotCoord, std::int32_t player) const;

    [[nodiscard]] std::int32_t IsValidLocation(const Unit&, PlotCoord, std::uint32_t options,
        PlotCoord* result = nullptr, std::int32_t range = INT32_MAX, PlacementFilter = {}) const;
    [[nodiscard]] bool IsAdjacentToLand(PlotCoord) const;
    [[nodiscard]] bool IsAdjacentToShallowWater(PlotCoord) const;
    [[nodiscard]] bool CanEmbarkTo(PlotCoord from, PlotCoord to, bool allow_embarked) const;
    [[nodiscard]] bool CanDisembarkTo(PlotCoord from, PlotCoord to, bool allow_unembarked,
        bool allow_naval) const;

    [[nodiscard]] UnitPlacement Validator() const;
    void BindPath(PathQueries&) const;
    void BindPath(PathSearch&) const;

private:
    [[nodiscard]] const UnitDefinition* Definition(std::int32_t type) const;
    [[nodiscard]] bool ShoreAllowed(const Plot& from, const Plot& to, std::uint32_t options) const;

#if 0 // XP2 scaffold
// GameCore::Rules::Players::Shared::Instance
public:
    // XP2 declaration 0x26ae6b0
    Placement();
    // XP2 declaration 0x26ae740
    const char * GetAgendaName(const char * szAgendaModifierID);
#endif // XP2 scaffold
};

[[nodiscard]] bool AreSameFormationClass(const UnitDefinition*, const UnitDefinition*);
[[nodiscard]] std::int32_t TurnAround(std::int32_t direction);
[[nodiscard]] bool IsBetterDefenderThan(const Unit* candidate, const Unit* incumbent);

}  // namespace c6::movement

#if 0 // XP2 scaffold
// GameCore::Unit::Placement::Parameters
namespace GameCore::Unit {
struct Placement::Parameters {
public:
    GameCore::PlotCoord m_kWhere;  // offset 0x0
    GameCore::DirectionTypes m_eFacingDirection;  // offset 0x8
    // No separate body
    Parameters();
    // No separate body
    Parameters(int, int, GameCore::DirectionTypes);
    // No separate body
    Parameters(const GameCore::PlotCoord &, GameCore::DirectionTypes);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Formation::PathNode
namespace GameCore::Formation {
class PathNode : public GameCore::Pathfinder::ResultNode {
public:
    // No separate body
    PathNode();
    // No separate body
    GameCore::FixedPoint GetMovesRemaining() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Pathfinder::Instance
namespace GameCore::Pathfinder {
class Instance {
public:
    // XP2 declaration 0x2a50340  stock constructor
    Instance();
    // XP2 declaration 0x2a50500
    // XP2 declaration 0x2a50570
    virtual ~Instance();  // virtual slot 0
    // No separate body
    bool IsPathStart(int, int);
    // No separate body
    bool IsMPCacheSafe() const;
    // No separate body
    bool SetMPCacheSafe(bool);
    // No separate body
    bool GetDataChangeInvalidatesCache() const;
    // No separate body
    bool SetDataChangeInvalidatesCache(bool);
    // No separate body
    bool GetAbort() const;
    // No separate body
    GameCore::Pathfinder::APointDelegate GetIsPathDestDelegate();
    // No separate body
    GameCore::Pathfinder::APointDelegate GetDestValidDelegate();
    // No separate body
    GameCore::Pathfinder::AHeuristicDelegate GetHeuristicDelegate();
    // No separate body
    GameCore::Pathfinder::ACostDelegate GetCostDelegate();
    // No separate body
    GameCore::Pathfinder::ACostDelegate SetCostDelegate(GameCore::Pathfinder::ACostDelegate);
    // No separate body
    GameCore::Pathfinder::AValidDelegate GetValidDelegate();
    // No separate body
    GameCore::Pathfinder::ANotifyChildDelegate GetNotifyChildDelegate();
    // No separate body
    GameCore::Pathfinder::ANotifyListDelegate GetNotifyListDelegate();
    // No separate body
    GameCore::Pathfinder::ANumExtraChildrenDelegate GetNumExtraChildrenDelegate();
    // No separate body
    GameCore::Pathfinder::ANumExtraChildrenDelegate SetNumExtraChildrenDelegate(GameCore::Pathfinder::ANumExtraChildrenDelegate);
    // No separate body
    GameCore::Pathfinder::AGetExtraChildDelegate GetExtraChildGetterDelegate();
    // No separate body
    GameCore::Pathfinder::AGetExtraChildDelegate SetExtraChildGetterDelegate(GameCore::Pathfinder::AGetExtraChildDelegate);
    // No separate body
    GameCore::Pathfinder::AEndDelegate GetUninitializeDelegate();
    // No separate body
    GameCore::Pathfinder::AEndDelegate SetUninitializeDelegate(GameCore::Pathfinder::AEndDelegate);
    // No separate body
    void * GetScratchPointer2();
protected:
    // No separate body
    void Reset();
    GameCore::Pathfinder::APointDelegate udIsPathDest;  // offset 0x8
    GameCore::Pathfinder::APointDelegate udDestValid;  // offset 0x20
    GameCore::Pathfinder::AHeuristicDelegate udHeuristic;  // offset 0x38
    GameCore::Pathfinder::ACostDelegate udCost;  // offset 0x50
    GameCore::Pathfinder::AValidDelegate udValid;  // offset 0x68
    GameCore::Pathfinder::ANotifyChildDelegate udNotifyChild;  // offset 0x80
    GameCore::Pathfinder::ANotifyListDelegate udNotifyList;  // offset 0x98
    GameCore::Pathfinder::ANumExtraChildrenDelegate udNumExtraChildrenDelegate;  // offset 0xb0
    GameCore::Pathfinder::AGetExtraChildDelegate udGetExtraChildDelegate;  // offset 0xc8
    GameCore::Pathfinder::ABeginDelegate udInitializeDelegate;  // offset 0xe0
    GameCore::Pathfinder::AEndDelegate udUninitializeDelegate;  // offset 0xf8
    const void * m_pData;  // offset 0x110
    int m_iColumns;  // offset 0x118
    int m_iRows;  // offset 0x11c
    int m_iXstart;  // offset 0x120
    int m_iYstart;  // offset 0x124
    int m_iXdest;  // offset 0x128
    int m_iYdest;  // offset 0x12c
    int m_iInfo;  // offset 0x130
    bool m_bWrapX;  // offset 0x134
    bool m_bWrapY;  // offset 0x135
    bool m_bForceReset;  // offset 0x136
    bool m_bIsMPCacheSafe;  // offset 0x137
    bool m_bDataChangeInvalidatesCache;  // offset 0x138
    bool m_bAbort;  // offset 0x139
    GameCore::Pathfinder::WorkingNode * m_pOpen;  // offset 0x140
    GameCore::Pathfinder::WorkingNode * m_pOpenTail;  // offset 0x148
    GameCore::Pathfinder::WorkingNode * m_pClosed;  // offset 0x150
    GameCore::Pathfinder::WorkingNode * m_pBest;  // offset 0x158
private:
    using WorkingNodeStack = Types::Vector<GameCore::Pathfinder::WorkingNode *, Types::LinearAlloc::Default<1, 0> >;
protected:
    GameCore::Pathfinder::Instance::WorkingNodeStack m_kStack;  // offset 0x160
    GameCore::Pathfinder::WorkingNode ** m_ppaaNodes;  // offset 0x178
    Platform::CriticalSection m_kLock;  // offset 0x180
    void * m_pScratchPtr1;  // offset 0x1c0
    void * m_pScratchPtr2;  // offset 0x1c8
    char m_ScratchBuffer[512];  // offset 0x1d0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Pathfinder::ResultNode
namespace GameCore::Pathfinder {
class ResultNode {
public:
    // XP2 declaration 0x26b0b90
    GameCore::Pathfinder::ResultNode & operator=(const GameCore::Pathfinder::ResultNode &);
    // XP2 declaration 0x26b17a0
    ResultNode(GameCore::Pathfinder::ResultNode &&);
    // XP2 declaration 0x2c05060
    ResultNode(const GameCore::Pathfinder::ResultNode &);
private:
    enum Flags { PLOT_INVISIBLE = 1, PLOT_ADJACENT_INVISIBLE = 2, };
public:
    GameCore::FixedPoint m_xData1;  // offset 0x0
    int m_iData2;  // offset 0x4
    int m_iFlags;  // offset 0x8
    short m_iX;  // offset 0xc
    short m_iY;  // offset 0xe
    // No separate body
    void ClearFlag(int);
    // No separate body
    GameCore::FixedPoint GetMovesRemaining() const;
    // XP2 declaration 0x2a539b0
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2bece60
// DWARF Rules_Movement.cpp:53; GameCore::Rules::Movement::Get()
GameCore::Rules::Movement::Instance & GameCore::Rules::Movement::Get();
#endif // XP2 scaffold: outside stock declarations
