#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Unit/Movement.hpp"

#include <array>
#include <atomic>
#include <future>
#include <mutex>
#include <set>
#include <thread>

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

struct TradePathCacheData {
    Simulation::Trade::Int owner = -1, best_road = -1;
    const std::set<Simulation::Trade::Int>* revealed = nullptr;
    const GameCore::Map::Player::Visibility::Instance* visibility = nullptr;
    bool human = false, major = false, water = false, land = false;
    Simulation::Trade::Int range = 0, land_refuel = 0, water_refuel = 0, destination_refuel = 3;
    std::array<bool, 64> war{};
    const Simulation::Trade::Node* parent = nullptr;
    const Simulation::Trade::Node* child = nullptr;
    Simulation::Trade::Int remaining_q8 = -256;
    bool refueled = false;

    Simulation::Trade::Int GetBestRoute() const;
    const GameCore::Map::Player::Visibility::Instance& GetPlayerVisibility() const;
    Simulation::Trade::Int GetOwner() const;
    bool GetOwnerIsMajor() const;
    bool IsWaterRouteAllowed() const;
    bool IsLandRouteAllowed() const;

};

struct MovementPathFinder final : Simulation::Movement::PathCallbacks {
    MovementPathFinder();
    ~MovementPathFinder() override;
    explicit MovementPathFinder(Simulation::Movement::Grid grid);
    void Initialize(const Simulation::Movement::InitializationParameters&);
    void Uninitialize();
    GameCore::Pathfinder::TwoLayer search;
    const Manager* game = nullptr;
    Simulation::Trade::Int owner = -1;
    TradePathCacheData cache{};

    bool TryLock();
    void ReleaseLock();
    void PathInitialize() override;
    void PathUninitialize() override;
    bool PathDest(Simulation::PlotCoord p) const override;
    bool PathDestValid(Simulation::PlotCoord p) const override;
    bool PathValid(Simulation::Trade::Node* parent, Simulation::Trade::Node& child) override;
    Simulation::Trade::Int PathCost(Simulation::Trade::Node& parent, Simulation::Trade::Node& child) override;
    bool PathAdd(Simulation::Trade::Node* parent, Simulation::Trade::Node& child, Simulation::Trade::Int event) override;
    void CalculateMovementPoints(const Simulation::Trade::Node* parent, const Simulation::Trade::Node* child);
    Simulation::Trade::Int PathNodeExtraChildrenCount(const Simulation::Trade::Node& node) const override;
    bool PathNodeGetExtraChildren(const Simulation::Trade::Node& node, Simulation::Trade::Int index, Simulation::PlotCoord& exit) const override;

    // Track the native critical section's recursive ownership without keeping
    // a system mutex locked across the singleton work-list return.
    std::mutex guard{};
    std::thread::id holder{};
    unsigned depth = 0;
};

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
