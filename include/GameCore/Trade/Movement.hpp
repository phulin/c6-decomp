#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Unit/Movement.hpp"

#include <array>
#include <atomic>
#include <future>
#include <mutex>
#include <set>
#include <thread>

namespace c6::trade {

using Int = std::int32_t;
using Nodes = std::vector<PlotCoord>;
using Node = movement::PathNode;
struct Manager;
struct Plot;
struct Edge;

struct TradePathCacheData {
    Int owner = -1, best_road = -1;
    const std::set<Int>* revealed = nullptr;
    bool human = false, major = false, water = false, land = false;
    Int range = 0, land_refuel = 0, water_refuel = 0, destination_refuel = 3;
    std::array<bool, 64> war{};
    const Node* parent = nullptr;
    const Node* child = nullptr;
    Int remaining_q8 = -256;
    bool refueled = false;

    Int GetBestRoute() const;
    const std::set<Int>& GetPlayerVisibility() const;
    Int GetOwner() const;
    bool GetOwnerIsMajor() const;
    bool IsWaterRouteAllowed() const;
    bool IsLandRouteAllowed() const;

};

struct MovementPathFinder final : movement::PathCallbacks {
    MovementPathFinder();
    explicit MovementPathFinder(movement::Grid grid);
    void Initialize(const movement::InitializationParameters&);
    void Uninitialize();
    movement::TwoLayer search;
    const Manager* game = nullptr;
    Int owner = -1;
    TradePathCacheData cache{};

    bool TryLock();
    void ReleaseLock();
    void PathInitialize() override;
    void PathUninitialize() override;
    bool PathDest(PlotCoord p) const override;
    bool PathDestValid(PlotCoord p) const override;
    bool PathValid(Node* parent, Node& child) override;
    Int PathCost(Node& parent, Node& child) override;
    bool PathAdd(Node* parent, Node& child, Int event) override;
    void CalculateMovementPoints(const Node* parent, const Node* child);
    Int PathNodeExtraChildrenCount(const Node& node) const override;
    bool PathNodeGetExtraChildren(const Node& node, Int index, PlotCoord& exit) const override;

    // Track the native critical section's recursive ownership without keeping
    // a system mutex locked across the singleton work-list return.
    std::mutex guard{};
    std::thread::id holder{};
    unsigned depth = 0;

public:
    // XP2 declaration 0x26aebd0
    // XP2 declaration 0x26aebe0
    void Destruct();
};

struct Movement {
    static Movement& Edit(const Manager&);
    const Map* map = nullptr;
    std::vector<std::unique_ptr<MovementPathFinder>> finders{};
    void Initialize(const std::function<std::uint32_t(std::uint32_t, std::uint32_t)>& option);
    void SetMaxPathFinders(std::uint32_t count);
    std::uint32_t GetMaxPathFinders() const;
    void Initialize(const Map& world);
    void Uninitialize();
    MovementPathFinder* AcquirePathFinder();
    bool TestPath(const Manager& game, Int owner, PlotCoord from, PlotCoord to,
                  std::uint32_t flags, Nodes* result);
    bool TestPath(MovementPathFinder* finder, const Manager& game, Int owner,
                  PlotCoord from, PlotCoord to, std::uint32_t flags, Nodes* result);
    bool GeneratePath(MovementPathFinder& finder, const Manager& game, Int owner,
                      PlotCoord from, PlotCoord to, std::uint32_t flags, Nodes* result);
    static bool IsOnlyWaterPlot(const Plot* plot);
    static bool IsOnlyLandPlot(const Plot* plot);
    static bool IsHardDomainTransition(const Plot* from, const Plot* to);

private:
    std::uint32_t maximum = 1;

public:
    // XP2 declaration 0x26677e0
    static GameCore::Trade::Movement & GetInstance();
    // XP2 declaration 0x2c0f420
    static void Construct();
    // XP2 declaration 0x2c0f440
    void Destruct();
    // XP2 declaration 0x2c10730
    int PathHeuristic(int iFromX, int iFromY, int iToX, int iToY, GameCore::FixedPoint cost);
};

struct PathfinderCachingJob {
    struct WorkEntry {
        Int owner;
        PlotCoord from, to;
        Edge* edge;

    public:
        // XP2 declaration 0x2bfdc20
        static void Construct();
        // XP2 declaration 0x2c04c10
        static void Construct(const PathfinderCachingJob::WorkEntry &);
        // XP2 declaration 0x2c04cd0
        static void Construct(PathfinderCachingJob::WorkEntry &&);
    };
    using Work = std::vector<WorkEntry>;
    using Claims = std::vector<long>;
    explicit PathfinderCachingJob(Manager&);
    PathfinderCachingJob(const PathfinderCachingJob&);
    Manager& game;
    Work* work = nullptr;
    Claims* claims = nullptr;
    Nodes result{};

    void Initialize(Work& entries, Claims& status);
    void Execute(MovementPathFinder* finder, WorkEntry& entry);
    void Execute();

public:
    // XP2 declaration 0x2bf95d0
    // XP2 declaration 0x2bf9600
    void Destruct();
};

struct JobSet {
    std::vector<PathfinderCachingJob*> submitted{};
    std::vector<std::future<void>> running{};
};

} // namespace c6::trade
