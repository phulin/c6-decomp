#pragma once

#include "XP2/Types.hpp"

#include <future>

namespace Simulation::Trade {

using Int = std::int32_t;
using Nodes = std::vector<PlotCoord>;
using Node = GameCore::Pathfinder::WorkingNode;
}

namespace GameCore::Trade { struct Manager; }

namespace Simulation::Trade {
struct Plot;
}

namespace GameCore::Trade { struct Edge; }

namespace GameCore::Trade {

struct MovementPathFinder;

struct Movement {
    Movement();
    ~Movement();
    static Movement& GetInstance(const Manager&);
    int PathHeuristic(int from_x, int from_y, int to_x, int to_y, GameCore::FixedPoint cost);
    static Movement& Edit(const Manager&);
    const GameCore::Map::IInstance* map = nullptr;
    std::vector<std::unique_ptr<MovementPathFinder>> finders{};
    void Initialize(const std::function<std::uint32_t(std::uint32_t, std::uint32_t)>& option);
    void SetMaxPathFinders(std::uint32_t count);
    std::uint32_t GetMaxPathFinders() const;
    void Initialize(const GameCore::Map::IInstance& world);
    void Uninitialize();
    MovementPathFinder* AcquirePathFinder();
    bool TestPath(const Manager& game, Simulation::Trade::Int owner, Simulation::PlotCoord from, Simulation::PlotCoord to,
                  std::uint32_t flags, Simulation::Trade::Nodes* result);
    bool TestPath(MovementPathFinder* finder, const Manager& game, Simulation::Trade::Int owner,
                  Simulation::PlotCoord from, Simulation::PlotCoord to, std::uint32_t flags, Simulation::Trade::Nodes* result);
    bool GeneratePath(MovementPathFinder& finder, const Manager& game, Simulation::Trade::Int owner,
                      Simulation::PlotCoord from, Simulation::PlotCoord to, std::uint32_t flags, Simulation::Trade::Nodes* result);
    static bool IsOnlyWaterPlot(const Simulation::Trade::Plot* plot);
    static bool IsOnlyLandPlot(const Simulation::Trade::Plot* plot);
    static bool IsHardDomainTransition(const Simulation::Trade::Plot* from, const Simulation::Trade::Plot* to);

private:
    std::uint32_t maximum = 1;
};

struct PathfinderCachingJob {
    struct WorkEntry {
        WorkEntry();
        WorkEntry(const WorkEntry&);
        WorkEntry(WorkEntry&&);
        Simulation::Trade::Int owner;
        Simulation::PlotCoord from, to;
        Edge* edge;
    };
    ~PathfinderCachingJob();
    using Work = std::vector<WorkEntry>;
    using Claims = std::vector<long>;
    explicit PathfinderCachingJob(Manager&);
    PathfinderCachingJob(const PathfinderCachingJob&);
    Manager& game;
    Work* work = nullptr;
    Claims* claims = nullptr;
    Simulation::Trade::Nodes result{};

    void Initialize(Work& entries, Claims& status);
    void Execute(MovementPathFinder* finder, WorkEntry& entry);
    void Execute();
};

} // namespace GameCore::Trade

namespace Simulation::Trade {

struct JobSet {
    std::vector<GameCore::Trade::PathfinderCachingJob*> submitted{};
    std::vector<std::future<void>> running{};
};

} // namespace Simulation::Trade
