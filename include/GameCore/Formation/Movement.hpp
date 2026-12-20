#pragma once

#include "GameCore/Pathfinder/Instance.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <vector>

namespace GameCore::AI::Planning { class Instance; struct PlotsOnly; }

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

} // namespace Simulation::Movement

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
    ~MovementPathFinder() override;
};

// A bound finder is borrowed until the pool changes.
struct Movement {
    explicit Movement(GameCore::Pathfinder::TwoLayer::Execution execution);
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
    template<class Output>
    static void searchWithPlanner(const Instance*, const AI::Planning::Instance&, Output&, bool, int, unsigned);
    void BreadthFirstSearch(const Simulation::Movement::PathFormation&, Simulation::PlotCoord origin, GameCore::AI::Planning::PlotsOnly&,
                            bool full_moves, std::int32_t turns, std::uint32_t flags);

private:
    std::uint32_t maximum = 1;

public:
    // XP2 declaration 0x2142ae0
    static GameCore::Formation::Movement & GetInstance();
    // XP2 declaration 0x2945f30
    ~Movement();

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
