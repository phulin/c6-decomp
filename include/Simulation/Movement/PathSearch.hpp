#pragma once

#include "Simulation/Movement/Placement.hpp"
#include "Simulation/Movement/Plot.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <optional>

namespace GameCore::Formation { struct Instance; }
namespace GameCore::Map { struct IInstance; }
namespace GameCore::Map::Route { class Manager; }
namespace GameCore::Map::Player::Visibility { struct Instance; }
namespace GameCore::Pathfinder { struct WorkingNode; }
namespace GameCore::Rules::Movement { struct Instance; }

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

    [[nodiscard]] PlotCoord FormationLocation() const;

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

} // namespace Simulation::Movement
