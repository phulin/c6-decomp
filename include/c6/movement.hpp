#pragma once

#include "c6/geometry.hpp"

#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <vector>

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

enum class ZoneOfControl { query, clear, slowed };

struct Values {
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
    [[nodiscard]] std::int32_t MovementCost(Values&, std::int32_t exit_moves_q8,
        ZoneOfControl selector, bool slowed_by_zoc, std::uint32_t flags = 0) const;

private:
    void CrossShore(Values&) const;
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
    } cache{};

    [[nodiscard]] PlotCoord location() const { return {x, y}; }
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
};

[[nodiscard]] std::uint32_t MoveOptionsToPlacementValidateOptions(std::uint32_t flags);

struct PathSearch {
    Grid grid;
    PlotCoord origin, destination;
    std::uint32_t flags;
    std::int32_t owner, domain, tribe;
    bool human, automated, can_attack, includes_land, includes_naval;
    std::uint32_t unit_limit;
    std::int32_t starting_q8, land_base, naval_base, maximum;
    PathQueries queries;
    PathPreview last{};
    bool abort = false;

    [[nodiscard]] bool PathDest(PlotCoord) const;
    [[nodiscard]] bool PathDestValid(PlotCoord, bool has_formation) const;
    [[nodiscard]] std::int32_t PathHeuristic(PlotCoord from, PlotCoord to,
        std::int32_t edge_q8) const;
    void PathNodeInitializeCache(const PathNode* parent, PathNode& child) const;
    void CalculateMovementPoints(const PathNode* parent, const PathNode& child);
    bool PathAdd(const PathNode* parent, PathNode& child, std::int32_t event);
    [[nodiscard]] bool PathValid(const PathNode* parent, PathNode& child);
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
    [[nodiscard]] bool HasAttacked() const;
    [[nodiscard]] bool MovementDisabledThisTurn() const;
};

using Units = std::map<Id, Unit>;

// The formation overload forwards a fresh filter copy to each unit query.
// Only the unit-level placement rules need to interpret the definition.
struct UnitDefinition;
using PlacementFilter = std::function<bool(const Plot*, const Unit*, const UnitDefinition*)>;
using UnitPlacement = std::function<std::int32_t(const Unit&, const PlotCoord&, std::uint32_t,
    PlotCoord*, std::int32_t, PlacementFilter)>;

struct Formation {
    std::vector<Id> members;
    std::int32_t remaining_q8 = 0;
    bool has_moved = false;
    bool moved_into_zoc = false;
    std::int32_t domain = -1;
    bool embarked = false;
    bool can_embark = false;
    bool can_attack = false;
    bool ignores_zoc = false;
    bool includes_ranged = false;
    bool can_capture = false;

    [[nodiscard]] bool IncludesUnitOfDomain(const Units&, std::int32_t domain) const;
    [[nodiscard]] bool HasMoved() const;
    [[nodiscard]] bool HasMovedIntoZOC() const;
    [[nodiscard]] bool CanAttack() const;
    [[nodiscard]] bool CanCapture() const;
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

// One owner's live units and formations, addressed by resolved component IDs.
struct Player {
    std::uint32_t civilization_level = 0;
    Units units;
    std::map<Id, Formation> formations;

    [[nodiscard]] std::int32_t GetFormationMovesRemaining(Id unit) const;
    [[nodiscard]] std::int32_t GetFormationMaxMoves(Id unit) const;
    void UpdateAttributes(Id formation, Reporter&);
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

}  // namespace c6::movement
