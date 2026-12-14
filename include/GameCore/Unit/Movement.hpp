#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Configuration/Player/SlotOrder.hpp"
#include "GameCore/Pathfinder/PathCache.hpp"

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

namespace GameCore::Player { struct Diplomacy; }
namespace GameCore::Map::Route { class Manager; }
namespace GameCore::Map::Player::Visibility { struct Instance; }
namespace GameCore::Player { struct ComponentID; }
namespace Simulation::Initialization { struct GrantPlayer; struct StartingGrants; }

namespace Simulation::Movement {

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

struct PathFeature {
    struct Movement {
        bool passthrough;
        bool destination;
    };
    std::optional<Movement> first_movement;
    std::int32_t danger;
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
    std::int32_t feature = -1, influence = 0;
    bool hills = false, canyon = false;
    std::optional<PathFeature> path_feature{};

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

}

namespace GameCore::Formation { struct Instance; }

namespace Simulation::Movement {

struct Values {
    Values();
    Values(const GameCore::Formation::Instance*, const Plot* from, const Plot* to, std::int32_t base,
           std::int32_t maximum_q8, std::int32_t remaining_q8, std::int32_t exit_moves_q8,
           ZoneOfControl);

    const GameCore::Formation::Instance* formation = nullptr;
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

}

namespace GameCore::Rules::Movement {

// One directed edge. Spatial queries and definition lookups are supplied by the caller.
struct Instance {
    Simulation::Movement::Parameters parameters;
    Simulation::Movement::Grid grid;
    Simulation::Movement::Plot from;
    Simulation::Movement::Plot to;
    Simulation::Movement::Ignores ignore;
    bool can_embark;
    bool river_in_direction;
    bool portal_has_exit;
    Simulation::Movement::Budget moves;
    const GameCore::Formation::Instance* formation = nullptr;

    // Query objects borrow this edge's plots and copy its budget.
    [[nodiscard]] Simulation::Movement::Values CostValues(std::int32_t exit_moves_q8, Simulation::Movement::ZoneOfControl) const &;

    [[nodiscard]] bool IsRiverCrossing() const;
    [[nodiscard]] bool IsBridgeBetweenPlots() const;
    void ToPlotCity(Simulation::Movement::Values&) const;
    void ToPlotTerrain(Simulation::Movement::Values&) const;
    void ToPlotFeature(Simulation::Movement::Values&) const;
    void ToPlotImprovement(Simulation::Movement::Values&) const;
    void AlongRoute(Simulation::Movement::Values&) const;
    void CrossingRiver(Simulation::Movement::Values&) const;
    void CrossingPortal(Simulation::Movement::Values&) const;
    void Embarking(Simulation::Movement::Values&) const;
    void Disembarking(Simulation::Movement::Values&) const;
    void ApplyMovementRules(Simulation::Movement::Values&) const;
    [[nodiscard]] std::int32_t MovementCostNoZOC() const;
    [[nodiscard]] std::int32_t MovementCost(bool slowed_by_zoc, std::uint32_t flags = 0) const;
    [[nodiscard]] std::int32_t MovementCost(Simulation::Movement::Values&, bool slowed_by_zoc,
        std::uint32_t flags = 0) const;

private:
    void CrossShore(Simulation::Movement::Values&) const;

public:
    // XP2 declaration 0x2bece70
    bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bece90
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2becea0
    static void Construct();
    // XP2 declaration 0x2beced0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2becee0
    void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2becf10
    void Uninitialize();
    // XP2 declaration 0x2beefe0
    void Destruct();
    // XP2 declaration 0x2bef000
    unsigned int GetID() const;
};

} // namespace GameCore::Rules::Movement

namespace GameCore::Pathfinder {

struct PackedCoord {
    std::uint16_t value;

    PackedCoord(std::uint32_t x, std::uint32_t y);
    [[nodiscard]] std::int32_t GetX() const;
    [[nodiscard]] std::int32_t GetY() const;
    [[nodiscard]] Simulation::PlotCoord GetCoord() const;
    bool operator==(const PackedCoord&) const = default;

};

// One pathfinder search owns the nodes. Parent links and the last edge's
// identities must stay valid for the duration of the search.
struct WorkingNode {
    std::int16_t x, y;
    const WorkingNode* parent = nullptr;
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

    [[nodiscard]] static WorkingNode MakeWorkingNode();

    void Clear();
    void PushChild(const WorkingNode& child);
    [[nodiscard]] Simulation::PlotCoord location() const { return {x, y}; }

public:
    // XP2 declaration 0x2a545d0
    void Destruct();
};

} // namespace GameCore::Pathfinder

namespace Simulation::Movement {

struct PathPreview {
    const GameCore::Pathfinder::WorkingNode* parent = nullptr;
    const GameCore::Pathfinder::WorkingNode* child = nullptr;
    std::int32_t cost_q8 = 0;
    std::int32_t remaining_q8 = 0;
    std::int32_t exit_q8 = 0;
    std::int32_t turn = 0;

    bool operator==(const PathPreview&) const = default;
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
    std::function<GameCore::Rules::Movement::Instance(PlotCoord, PlotCoord)> edge;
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
    const GameCore::Map::Route::Manager* portals = nullptr; // Borrowed; null when the world has no route manager.
    std::function<bool(std::uint32_t)> is_automated;
    std::function<std::int32_t(PlotCoord)> location_layer{};
    // When bound, the search uses the owner's live visibility instead of
    // the individually supplied visible, revealed and adjacent count queries.
    std::function<const GameCore::Map::Player::Visibility::Instance&(std::int32_t)> player_visibility{};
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
    const GameCore::Formation::Instance* group = nullptr;
    const GameCore::Map::Player::Visibility::Instance* sight = nullptr;
    const GameCore::Map::IInstance* map = nullptr;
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
    [[nodiscard]] const GameCore::Map::Player::Visibility::Instance* GetPlayerVisibility() const;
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
    [[nodiscard]] std::int32_t PathCost(const GameCore::Pathfinder::WorkingNode& parent, const GameCore::Pathfinder::WorkingNode& child);
    [[nodiscard]] std::int32_t PathNodeExtraChildrenCount(const GameCore::Pathfinder::WorkingNode&) const;
    bool PathNodeGetExtraChildren(const GameCore::Pathfinder::WorkingNode&, std::int32_t index, PlotCoord& result) const;

    [[nodiscard]] bool PathDest(PlotCoord) const;
    [[nodiscard]] bool PathDestValid(PlotCoord, bool has_formation) const;
    [[nodiscard]] std::int32_t PathHeuristic(PlotCoord from, PlotCoord to,
        std::int32_t edge_q8) const;
    void PathNodeInitializeCache(const GameCore::Pathfinder::WorkingNode* parent, GameCore::Pathfinder::WorkingNode& child) const;
    void CalculateMovementPoints(const GameCore::Pathfinder::WorkingNode* parent, const GameCore::Pathfinder::WorkingNode& child);
    bool PathAdd(const GameCore::Pathfinder::WorkingNode* parent, GameCore::Pathfinder::WorkingNode& child, std::int32_t event);
    [[nodiscard]] bool PathValid(const GameCore::Pathfinder::WorkingNode* parent, GameCore::Pathfinder::WorkingNode& child);

};

enum class Territory { none, friendly, neutral, enemy };

}

namespace GameCore::Unit {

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
    Simulation::Movement::Territory territory = Simulation::Movement::Territory::none;
    std::int32_t jump_range = 0;
    bool can_paradrop = false;
    std::int32_t direct_loyalty_damage = 0;

    const GameCore::Player::Diplomacy* diplomacy = nullptr;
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

public:
    // XP2 declaration 0x2c2cac0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

namespace Simulation::Movement {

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
    GameCore::Unit::MovementModifiers modifiers{};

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
    const Initialization::GrantPlayer* movement_owner = nullptr;
    bool immobile = false;

    [[nodiscard]] std::int32_t GetDomain() const;
    [[nodiscard]] bool IsEmbarked() const;
    // The movement flags and bonus attack count live on this shared unit.
    [[nodiscard]] const GameCore::Unit::MovementModifiers& GetMovementModifiers() const;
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

}

namespace GameCore::Formation {

struct Instance {
    Instance();
    explicit Instance(std::vector<Simulation::Movement::Id> initial) : members(std::move(initial)) {}
    std::vector<Simulation::Movement::Id> members;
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

    GameCore::Pathfinder::ResultNodeArray cache{};
    bool evaluating = false;
    Simulation::Movement::Id id = UINT32_MAX;
    std::int32_t owner = 0;
    Simulation::PlotCoord location = Simulation::PlotCoord::Default();
    std::optional<std::uint64_t> archive_id{};

    void Initialize(std::int32_t player);
    [[nodiscard]] Simulation::Movement::Id GetID() const;
    [[nodiscard]] std::int32_t GetOwner() const;
    [[nodiscard]] GameCore::Player::ComponentID GetComponentID() const;
    [[nodiscard]] std::optional<std::uint64_t>& GetAutoArchive();
    void PostAutoArchiveCreate(Simulation::Initialization::StartingGrants&);
    [[nodiscard]] const Simulation::PlotCoord& GetLocation() const;
    [[nodiscard]] const std::vector<Simulation::Movement::Id>& GetUnits() const;
    [[nodiscard]] std::int32_t GetBarbarianTribeIndex(Simulation::Initialization::StartingGrants&) const;
    [[nodiscard]] bool CanEmbark() const;
    [[nodiscard]] bool IncludesUnitOfClass(Simulation::Initialization::StartingGrants&, std::int32_t) const;
    [[nodiscard]] bool IncludesRangedCombatUnits() const;
    [[nodiscard]] bool IncludesReligiousCombatUnits(Simulation::Initialization::StartingGrants&) const;
    [[nodiscard]] std::uint32_t GetUnits(const Simulation::Movement::Units&, std::vector<const Simulation::Movement::Unit*>& out) const;
    [[nodiscard]] std::int32_t GetReligionType(const Simulation::Movement::Units&) const;
    [[nodiscard]] std::int32_t GetDomain() const;
    [[nodiscard]] bool IgnoresZOC() const;
    [[nodiscard]] bool GetIgnoreCost(const Simulation::Movement::Units&) const;
    [[nodiscard]] bool GetIgnoreCliffs(const Simulation::Movement::Units&) const;
    [[nodiscard]] bool IncludesUnitOfDomain(const Simulation::Movement::Units&, std::int32_t domain) const;
    [[nodiscard]] bool HasMoved() const;
    [[nodiscard]] bool HasMovedIntoZOC() const;
    [[nodiscard]] bool IsEmbarked() const;
    [[nodiscard]] bool CanAttack() const;
    [[nodiscard]] bool CanCapture() const;
    [[nodiscard]] std::int32_t GetFormationsMoves(const Simulation::Movement::Units&,
        std::int32_t (Simulation::Movement::Unit::*query)(std::int32_t) const, std::int32_t domain) const;
    [[nodiscard]] std::int32_t GetBaseMoves(const Simulation::Movement::Units&, std::int32_t requested_domain = -1) const;
    [[nodiscard]] std::int32_t GetMaxMoves(const Simulation::Movement::Units&) const;
    [[nodiscard]] std::int32_t GetMovesRemaining() const;
    [[nodiscard]] bool CanMove() const;
    [[nodiscard]] Simulation::Movement::Ignores GetIgnores(const Simulation::Movement::Units&, std::int32_t terrain,
        std::int32_t feature) const;
    [[nodiscard]] std::int32_t IsValidLocation(const Simulation::Movement::Units& owner_units, const Simulation::PlotCoord& location,
        std::uint32_t options, Simulation::PlotCoord* result, std::int32_t range, Simulation::Movement::PlacementFilter filter,
        const Simulation::Movement::UnitPlacement& validate) const;
    void SetHasMoved(Simulation::Movement::Units&, bool value);

public:
    // XP2 declaration 0x293bdf0
    void Destruct();
};

} // namespace GameCore::Formation

namespace Simulation::Movement {

struct PathFormation {
    const GameCore::Formation::Instance* formation;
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
    virtual bool PathNodeAdd(GameCore::Pathfinder::WorkingNode&, std::int32_t) { return true; }
    virtual bool PathValid(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode&) { return true; }
    virtual std::int32_t PathCost(GameCore::Pathfinder::WorkingNode&, GameCore::Pathfinder::WorkingNode&) { return 256; }
    virtual bool PathAdd(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode&, std::int32_t) { return true; }
    virtual bool PathDest(PlotCoord) const { return false; }
    virtual bool PathDestValid(PlotCoord) const { return true; }
    virtual std::int32_t PathNodeExtraChildrenCount(const GameCore::Pathfinder::WorkingNode&) const { return 0; }
    virtual bool PathNodeGetExtraChildren(const GameCore::Pathfinder::WorkingNode&, std::int32_t, PlotCoord&) const {
        return false;
    }
};

}

namespace GameCore::Pathfinder { struct TwoLayer; }

namespace Simulation::Movement {

// Formation callbacks borrow PathFormation during initialization. Other
// delegates receive the current data pointer, also used for reuse checks.
struct PathDelegates {
    using Destination = std::function<std::int32_t(PlotCoord, const void*, GameCore::Pathfinder::TwoLayer&)>;
    using Heuristic = std::function<std::int32_t(const PathSearch&, PlotCoord, PlotCoord, std::int32_t)>;
    using Node = std::function<std::int32_t(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode&, std::int32_t, const void*, GameCore::Pathfinder::TwoLayer&)>;
    using Cost = std::function<std::int32_t(GameCore::Pathfinder::WorkingNode&, GameCore::Pathfinder::WorkingNode&, std::int32_t, const void*, GameCore::Pathfinder::TwoLayer&)>;
    using Initializer = std::function<void(const void*, const PathFormation*, GameCore::Pathfinder::TwoLayer&)>;

    Destination is_path_dest, dest_valid;
    Heuristic heuristic;
    Cost edge_cost;
    Node valid, notify_child, notify_list;
    std::function<std::int32_t(const GameCore::Pathfinder::WorkingNode&, GameCore::Pathfinder::TwoLayer&)> extra_count;
    std::function<bool(const GameCore::Pathfinder::WorkingNode&, std::int32_t, PlotCoord&, GameCore::Pathfinder::TwoLayer&)> extra_child;
    Initializer initialize;
    std::function<void(GameCore::Pathfinder::TwoLayer&)> uninitialize;
};

PathDelegates BindCallbacks(PathCallbacks&);

struct InitializationParameters {
    Grid grid{};
    PathDelegates delegates{};
    const void* data = nullptr;

    InitializationParameters();
    explicit InitializationParameters(const GameCore::Map::IInstance&);
};

} // namespace Simulation::Movement

namespace GameCore::Pathfinder {

class Instance : public Simulation::Movement::PathDelegates {
public:
    Instance();
    virtual ~Instance();
    void UninitializeInstance();
    Simulation::Movement::PathSearch path{};
    GameCore::Pathfinder::WorkingNode* last_node = nullptr;
    bool reset_on_data_change = false;
    bool force_reset = false;
    void* scratch1 = nullptr;
    void* scratch2 = nullptr;
protected:
    const void* data = nullptr;
    std::recursive_mutex lock;
    std::vector<WorkingNode> normal_nodes;
    std::list<WorkingNode*> open;
    std::vector<WorkingNode*> closed, pending;
};

// The node arrays own every link, including the chain borrowed by CopyPath.
// Configure queries for the active formation, layer and final destination.
struct TwoLayer : Instance {
    struct Execution {
        bool app_thread;
        bool core_executing;
    };

    TwoLayer();
    explicit TwoLayer(Simulation::Movement::Grid grid, Execution execution, Simulation::Movement::PathCallbacks* delegates = nullptr);
    TwoLayer(const TwoLayer&) = delete;
    TwoLayer& operator=(const TwoLayer&) = delete;
    Execution execution{};

    [[nodiscard]] std::int32_t GetWidth() const;
    [[nodiscard]] std::int32_t GetHeight() const;
    void SetWrap(bool x, bool y);
    void ForceReset();
    void SetScratchPointer1(void*);
    void SetScratchPointer2(void*);
    void SetData(const void*);
    void SetAbort(bool);
    [[nodiscard]] void* GetScratchPointer1();
    [[nodiscard]] Simulation::Movement::PathSearch& GetScratchBuffer();
    [[nodiscard]] WorkingNode* GetLastNode();
    [[nodiscard]] const GameCore::Map::IInstance::Plot* GetPathEndTurnPlot() const;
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
    [[nodiscard]] bool IsPathDest(Simulation::PlotCoord);
    std::int32_t udFunc(const Node&, WorkingNode*, WorkingNode&, std::int32_t event);
    std::int32_t udFunc(const Cost&, WorkingNode&, WorkingNode&, std::int32_t event);

    void InitializeInstance(const Simulation::Movement::InitializationParameters&);
    void Initialize(const Simulation::Movement::InitializationParameters&);
    void Uninitialize();
    void GetLock();
    bool TryLock();
    void ReleaseLock();

    bool GeneratePath(const Simulation::Movement::PathFormation&, Simulation::PlotCoord from, Simulation::PlotCoord to,
                      std::uint32_t flags, bool reuse);
    bool GenerateInstancePath(const Simulation::Movement::PathFormation* input, Simulation::PlotCoord from, Simulation::PlotCoord to,
                              std::uint32_t flags, bool reuse);
    bool GenerateInstancePath(const Simulation::Movement::PathFormation& input, Simulation::PlotCoord from, Simulation::PlotCoord to,
                              std::uint32_t flags, bool reuse) {
        return GenerateInstancePath(&input, from, to, flags, reuse);
    }
    [[nodiscard]] bool isValid(Simulation::PlotCoord) const;
    [[nodiscard]] std::int32_t xRange(std::int32_t x) const;
    [[nodiscard]] std::int32_t yRange(std::int32_t y) const;
    WorkingNode& normal(Simulation::PlotCoord);
    WorkingNode& GetPartialMoveNode(Simulation::PlotCoord);
    bool PathNodeAdd(WorkingNode&, std::int32_t event);
    void AddToOpen(WorkingNode&);
    void UpdateOpenNode(WorkingNode&);
    WorkingNode* GetBest();
    void Push(WorkingNode&);
    WorkingNode* Pop();
    void UpdateParents(WorkingNode&);
    void LinkChild(WorkingNode& parent, WorkingNode& child);
    void CreateChildren(WorkingNode& parent);
    std::int32_t Step();

private:
    std::vector<WorkingNode> partial_nodes;

public:
    // XP2 declaration 0x2a53e80
    // XP2 declaration 0x2a53ec0
    void Destruct();
};

} // namespace GameCore::Pathfinder

namespace Simulation::Movement {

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

}

namespace GameCore::AI::Planning {

struct PlotsOnly {
    using iterator = Simulation::PlotCoord*;

    std::vector<Simulation::PlotCoord> positions{};
    bool require_moves = false;

    void Initialize(const Simulation::Movement::Unit&, bool moves_required, std::int32_t turns);
    [[nodiscard]] bool GetsCombatInfo() const;
    void AddReachablePosition(Simulation::PlotCoord, Simulation::PlotCoord parent, std::uint32_t turn,
                              std::int32_t remaining_q8, bool combat);

public:
    // XP2 declaration 0x213cd30
    // DWARF: GameCore::AI::Planning::PlotsOnly::iterator begin();
    iterator begin();
    // XP2 declaration 0x213cd40
    // DWARF: GameCore::AI::Planning::PlotsOnly::iterator end();
    iterator end();
    // XP2 declaration 0x21b78b0
    static void Construct();
    // XP2 declaration 0x21b78c0
    void Destruct();
};

} // namespace GameCore::AI::Planning

namespace GameCore::Formation {

struct MovementPathFinder final : GameCore::Pathfinder::TwoLayer {
    MovementPathFinder();
    void Initialize(const Simulation::Movement::InitializationParameters&);
    void Uninitialize();

    const GameCore::Formation::Instance* formation = nullptr;
    std::uint32_t move_flags = 0;
    std::int32_t max_turns = 0, minimum_moves = 0;
    Simulation::Movement::ReachabilityQueries reach{};

    [[nodiscard]] bool BreadthFirstPathDest(Simulation::PlotCoord) const;
    [[nodiscard]] std::int32_t BreadthFirstPathHeuristic(Simulation::PlotCoord, Simulation::PlotCoord, std::int32_t) const;
    void CustomMovesRemainingPathInitialize(const Simulation::Movement::PathFormation&);
    bool BreadthFirstPathValid(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode&);
    bool BreadthFirstPlanningPathNodeAdd(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode&, std::int32_t event);
    bool BreadthFirstPlanningChildNodeAdd(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode&, std::int32_t event);

public:
    // XP2 declaration 0x294b940
    // XP2 declaration 0x294b950
    void Destruct();
};

// A bound finder is borrowed until the pool changes.
struct Movement {
    // Linux XP2 RVA 0x2945f10
    explicit Movement(GameCore::Pathfinder::TwoLayer::Execution execution) : execution(execution) {}
    GameCore::Pathfinder::TwoLayer::Execution execution;
    const GameCore::Map::IInstance* map = nullptr;
    std::vector<std::unique_ptr<MovementPathFinder>> finders{};

    [[nodiscard]] static bool ConsumesAllMoves(const Instance*, const GameCore::Map::IInstance::Plot*, const GameCore::Map::IInstance::Plot*,
        const GameCore::Map::IInstance::Plot*);
    [[nodiscard]] static bool CostsOnlyOne(const Instance*, const GameCore::Map::IInstance::Plot*, const GameCore::Map::IInstance::Plot*,
        const GameCore::Map::IInstance::Plot*);
    void SetMaxPathFinders(std::uint32_t);
    [[nodiscard]] std::uint32_t GetMaxPathFinders() const;
    void Initialize(const std::function<std::uint32_t(std::uint32_t, std::uint32_t)>& option);
    void Initialize(const GameCore::Map::IInstance&);
    void Uninitialize();
    MovementPathFinder* AcquirePathFinder();
    void BreadthFirstSearch(const Simulation::Movement::PathFormation&, Simulation::PlotCoord origin, GameCore::AI::Planning::PlotsOnly&,
                            bool full_moves, std::int32_t turns, std::uint32_t flags);

private:
    std::uint32_t maximum = 1;

public:
    // XP2 declaration 0x2142ae0
    static GameCore::Formation::Movement & GetInstance();
    // XP2 declaration 0x2945f30
    void Destruct();

    template<class Planning>
    static void BreadthFirstSearch(const GameCore::Formation::Instance* pkFormation, Planning& output,
                                   bool bResetMovement, int iNumTurns, unsigned int uiModifiers);

    template<class Planning>
    int BreadthFirstPlanningPathNodeAdd(GameCore::Pathfinder::WorkingNode* pkParent,
                                        GameCore::Pathfinder::WorkingNode* pkNode, int data,
                                        const void* pointer, GameCore::Pathfinder::Instance* pkFinder);

    template<class Planning>
    int BreadthFirstPlanningChildNodeAdd(GameCore::Pathfinder::WorkingNode* pkParent,
                                         GameCore::Pathfinder::WorkingNode* pkNode, int data,
                                         const void* pointer, GameCore::Pathfinder::Instance* pkFinder);
};

template<> void Movement::BreadthFirstSearch<GameCore::AI::Planning::Instance>(const GameCore::Formation::Instance* pkFormation, GameCore::AI::Planning::Instance& output, bool bResetMovement, int iNumTurns, unsigned int uiModifiers);

template<> int Movement::BreadthFirstPlanningPathNodeAdd<GameCore::AI::Planning::Instance>(GameCore::Pathfinder::WorkingNode* pkParent, GameCore::Pathfinder::WorkingNode* pkNode, int data, const void* pointer, GameCore::Pathfinder::Instance* pkFinder);

template<> int Movement::BreadthFirstPlanningChildNodeAdd<GameCore::AI::Planning::Instance>(GameCore::Pathfinder::WorkingNode* pkParent, GameCore::Pathfinder::WorkingNode* pkNode, int data, const void* pointer, GameCore::Pathfinder::Instance* pkFinder);

} // namespace GameCore::Formation

namespace Simulation::Movement {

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

}

namespace GameCore::Player {

// Component IDs retain their generation for reports. Iteration follows the
// recycled slot number, while Find ignores the generation.
class Formations : private std::map<Simulation::Movement::Id, GameCore::Formation::Instance, Simulation::Initialization::SlotOrder> {
    using List = std::map<Simulation::Movement::Id, GameCore::Formation::Instance, Simulation::Initialization::SlotOrder>;
public:
    Formations(std::int32_t player = -1);
    void Initialize(std::int32_t player);
    void Reset();
    void Uninitialize();
    GameCore::Formation::Instance* CreateAt(Simulation::Movement::Id id);
    [[nodiscard]] Simulation::Movement::Id Capacity() const;
    void Clear();
    void Destroy();
    void Reserve(Simulation::Movement::Id count);
    GameCore::Formation::Instance* AddAt(Simulation::Movement::Id id);
    void SetSlotID(Simulation::Movement::Id slot, Simulation::Movement::Id id);
    [[nodiscard]] const GameCore::Formation::Instance* Find(Simulation::Movement::Id id) const;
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
    Simulation::Initialization::ComponentSlots slots{};

public:
    // XP2 declaration 0x2b04de0
    void Destruct();
};

} // namespace GameCore::Player

namespace Simulation::Movement {

// One owner's live units and formations, addressed by resolved component IDs.
struct Player {
    std::uint32_t civilization_level = 0;
    Units units;
    GameCore::Player::Formations formations;

    [[nodiscard]] const GameCore::Formation::Instance* GetFormation(Id unit) const;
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

    const GameCore::Player::Diplomacy* diplomacy = nullptr;
    [[nodiscard]] bool enforces() const;
    [[nodiscard]] bool IsBlockedEntry(std::int32_t type) const;
    [[nodiscard]] bool HasEmbarkUnitPass(std::int32_t type) const;
    void AddEmbarkUnitPass(std::int32_t type);
    void RemoveEmbarkUnitPass(std::int32_t type);
};

using UnitIDs = std::span<const GameCore::Player::ComponentID>;
using Occupants = std::span<const Unit* const>;

}

namespace GameCore::Rules::Players::Shared {

// Bound to one formation. Supply live locations, ordered occupancy by layer
// (including nulls), definition indices and current player state.
struct Instance {
    const GameCore::Map::IInstance& map;
    const GameCore::Formation::Instance& formation;
    const Simulation::Movement::Units& units;
    std::int32_t owner, layer;
    std::map<std::int32_t, Simulation::Movement::UnitDefinition> definitions{};
    std::map<std::int32_t, Simulation::Movement::PlacementPlayer> players{};
    Simulation::Movement::Relations relations{};
    bool unlock_embarkation = false;
    std::vector<Simulation::Movement::EmbarkGrant> technologies{}, civics{};
    std::function<const Simulation::Movement::Plot&(Simulation::PlotCoord)> plot{};
    std::function<Simulation::PlotCoord(const Simulation::Movement::Unit&)> location{};
    std::function<bool(const Simulation::Movement::Unit&)> delayed_death{};
    std::function<Simulation::Movement::Occupants(Simulation::PlotCoord, std::int32_t)> occupants{};
    std::function<bool(std::int32_t, Simulation::PlotCoord)> visible{}, hidden_visible{};
    bool clans_active = false;
    std::function<std::optional<std::int32_t>(std::int32_t, std::int32_t)> bribe_turns{};
    std::function<bool(std::int32_t)> clan_excludes{};
    std::function<const Simulation::Movement::Plot*(const Simulation::Movement::Unit&, Simulation::PlotCoord, std::int32_t, bool, Simulation::Movement::PlacementFilter)>
        find_alternate{};
    std::map<std::int32_t, Simulation::Movement::ImprovementControl> improvements{};
    std::function<bool(const Simulation::Movement::Unit&)> dead{}, zoc{};
    // Optional live lookup for the first member. Otherwise use the resolved layer.
    std::function<std::int32_t(std::int32_t, Simulation::Movement::Id, Simulation::PlotCoord)> unit_layer{};
    std::uint32_t plot_unit_limit = 1;

    [[nodiscard]] std::int32_t GetLocationLayer(Simulation::PlotCoord formation_location) const;
    [[nodiscard]] bool ExertsZOC(const Simulation::Movement::Unit&) const;
    void CheckImprovementZOC(bool& found, std::int32_t player, Simulation::PlotCoord center, Simulation::PlotCoord pos) const;
    [[nodiscard]] bool IsInEnemyZOC(std::int32_t player, std::int32_t domain, std::int32_t religion,
        GameCore::LayeredPlotCoord location, Simulation::PlotCoord final_destination, bool full) const;
    [[nodiscard]] bool IsInEnemyZOC(std::int32_t player, std::int32_t domain, std::int32_t religion,
        GameCore::LayeredPlotCoord location, const GameCore::Map::IInstance::Plot* final_destination, bool full) const;
    [[nodiscard]] bool IsSlowedByZOC(Simulation::PlotCoord formation_location, Simulation::PlotCoord to,
        std::optional<Simulation::PlotCoord> exception) const;
    [[nodiscard]] bool IsSlowedByZOC(Simulation::PlotCoord to, std::optional<Simulation::PlotCoord> exception,
        const Simulation::Movement::PathSearch&) const;
    [[nodiscard]] bool IsAtWarWith(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool HasOpenBordersFrom(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool AreOnSameTeam(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool CanEmbark(std::int32_t player, std::int32_t type) const;
    [[nodiscard]] bool CanEmbark(const Simulation::Movement::Unit&) const;
    [[nodiscard]] bool AreTheSameType(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool AreUnitsOfSameType(const Simulation::Movement::Unit&, const Simulation::Movement::Unit&, bool) const;
    [[nodiscard]] static bool CanShareLocation(const Simulation::Movement::Unit*, const Simulation::Movement::Unit*) noexcept;
    [[nodiscard]] static std::int32_t Validate(const Simulation::Movement::Unit*, bool) noexcept;
    [[nodiscard]] static std::int32_t ValidateRange(const Simulation::Movement::Unit*, std::int32_t, bool) noexcept;
    [[nodiscard]] bool AreRivalUnits(const Simulation::Movement::Unit&, const Simulation::Movement::Unit&) const;
    [[nodiscard]] std::uint32_t GetFriendlyUnitsOfTypeCount(const Simulation::Movement::Unit&, Simulation::Movement::Occupants, bool) const;
    [[nodiscard]] std::uint32_t GetFriendlyUnitsOfTypeCount(Simulation::Movement::Occupants, bool) const;
    [[nodiscard]] std::uint32_t GetVisibleOpposingUnits(std::int32_t player, Simulation::Movement::Occupants,
        std::vector<const Simulation::Movement::Unit*>& result) const;
    [[nodiscard]] std::uint32_t GetVisibleOpposingUnits(std::int32_t player, std::span<Simulation::Movement::Unit* const>,
        std::vector<Simulation::Movement::Unit*>& result) const;
    [[nodiscard]] bool HasVisibleEnemyUnit(std::int32_t player, Simulation::Movement::Occupants) const;
    [[nodiscard]] bool HasVisibleEnemyUnit(std::int32_t player, Simulation::Movement::Occupants, bool* obstructs) const;
    [[nodiscard]] bool HasEnemyUnit(std::int32_t player, Simulation::Movement::Occupants) const;
    [[nodiscard]] bool HasRivalUnit(const GameCore::Formation::Instance&, Simulation::Movement::Occupants) const;
    [[nodiscard]] bool HasVisibleEnemyUnit(const GameCore::Formation::Instance*, Simulation::Movement::Occupants) const;
    [[nodiscard]] bool HasEnemyUnit(std::int32_t player, Simulation::Movement::Occupants, bool* obstructs) const;
    [[nodiscard]] bool HasRivalUnit(const GameCore::Formation::Instance&, Simulation::Movement::Occupants, bool* obstructs) const;
    [[nodiscard]] bool HasVisibleEnemyUnit(const GameCore::Formation::Instance*, Simulation::Movement::Occupants, bool* obstructs) const;

    [[nodiscard]] bool IsUnitVisible(std::int32_t player, const Simulation::Movement::Unit*, std::uint32_t flags) const;
    [[nodiscard]] const Simulation::Movement::Unit* GetBestDefender(Simulation::PlotCoord, std::int32_t defender_owner,
        std::int32_t attacker_owner, const Simulation::Movement::Unit* attacker, std::uint32_t flags) const;
    [[nodiscard]] const Simulation::Movement::PlacementDistrict* GetEnemyDistrict(Simulation::PlotCoord, std::int32_t player) const;
    bool IsEnemyAt(const Simulation::Movement::Unit& unit, int x, int y) const;
    bool IsEnemyAt(const Simulation::Movement::Unit& unit, const GameCore::Map::IInstance::Plot* plot) const;
    bool HasReligiousDefender(Simulation::Movement::UnitIDs list, int defender, int attacker, uint32_t options) const;
    bool HasRivalUnit(const GameCore::Formation::Instance& group, Simulation::Movement::UnitIDs list) const;
    bool HasRivalUnit(Simulation::Movement::UnitIDs first, Simulation::Movement::UnitIDs second) const;
    [[nodiscard]] bool IsEnemyAt(const Simulation::Movement::Unit&, Simulation::PlotCoord) const;
    [[nodiscard]] bool IsEnemyCity(Simulation::PlotCoord, std::int32_t player) const;

    [[nodiscard]] std::int32_t IsValidLocation(const Simulation::Movement::Unit&, Simulation::PlotCoord, std::uint32_t options,
        Simulation::PlotCoord* result = nullptr, std::int32_t range = INT32_MAX, Simulation::Movement::PlacementFilter = {}) const;
    [[nodiscard]] bool IsAdjacentToLand(Simulation::PlotCoord) const;
    [[nodiscard]] bool IsAdjacentToShallowWater(Simulation::PlotCoord) const;
    [[nodiscard]] bool CanEmbarkTo(Simulation::PlotCoord from, Simulation::PlotCoord to, bool allow_embarked) const;
    [[nodiscard]] bool CanDisembarkTo(Simulation::PlotCoord from, Simulation::PlotCoord to, bool allow_unembarked,
        bool allow_naval) const;

    [[nodiscard]] Simulation::Movement::UnitPlacement Validator() const;
    void BindPath(Simulation::Movement::PathQueries&) const;
    void BindPath(Simulation::Movement::PathSearch&) const;

private:
    [[nodiscard]] const Simulation::Movement::UnitDefinition* Definition(std::int32_t type) const;
    [[nodiscard]] bool ShoreAllowed(const Simulation::Movement::Plot& from, const Simulation::Movement::Plot& to, std::uint32_t options) const;

public:
    // XP2 declaration 0x26ae6b0
    static void Construct();
    // XP2 declaration 0x26ae740
    const char * GetAgendaName(const char * szAgendaModifierID);
};

} // namespace GameCore::Rules::Players::Shared

namespace Simulation::Movement {

[[nodiscard]] bool AreSameFormationClass(const UnitDefinition*, const UnitDefinition*);
[[nodiscard]] std::int32_t TurnAround(std::int32_t direction);
[[nodiscard]] bool IsBetterDefenderThan(const Unit* candidate, const Unit* incumbent);

}  // namespace Simulation::Movement
