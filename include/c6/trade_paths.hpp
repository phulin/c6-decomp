#pragma once

#include "c6/movement.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Trade::TradePathCacheData
public:
    // No separate body
    const GameCore::Player::Instance & GetOwnerInstance() const;
    // No separate body
    GameCore::PlayerTypes GetPlayer() const;
    // No separate body
    const GameCore::Player::Instance & GetPlayerInstance() const;
    // No separate body
    bool IsHuman() const;
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Trade::MovementPathFinder
public:
    // XP2 declaration 0x26aebd0
    // XP2 declaration 0x26aebe0
    virtual ~MovementPathFinder();  // virtual slot 0
#endif // XP2 scaffold
};

struct Movement {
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
};

struct PathfinderCachingJob {
    struct WorkEntry {
        Int owner;
        PlotCoord from, to;
        Edge* edge;
    };
    using Work = std::vector<WorkEntry>;
    using Claims = std::vector<long>;
    Manager& game;
    Work* work = nullptr;
    Claims* claims = nullptr;
    Nodes result{};

    void Initialize(Work& entries, Claims& status);
    void Execute(MovementPathFinder* finder, WorkEntry& entry);
    void Execute();

#if 0 // XP2 scaffold
// GameCore::Trade::PathfinderCachingJob
public:
    // XP2 declaration 0x2c04f20  stock constructor
    PathfinderCachingJob(const GameCore::Trade::PathfinderCachingJob &);
    // XP2 declaration 0x2bf9580  stock constructor
    PathfinderCachingJob();
    // XP2 declaration 0x2bf95d0
    // XP2 declaration 0x2bf9600
    virtual ~PathfinderCachingJob();  // virtual slot 0
#endif // XP2 scaffold
};

struct JobSet {
    std::vector<PathfinderCachingJob*> submitted{};
    std::vector<std::future<void>> running{};
};

} // namespace c6::trade

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Trade::Movement
namespace GameCore::Trade {
class Movement {
private:
    enum class Modifiers : int { NO_MODIFIERS = 0, };
public:
    // XP2 declaration 0x2c0f420
    Movement();
    // XP2 declaration 0x2c0f440
    ~Movement();
    // No separate body
    static void MoveTo(GameCore::Formation::Instance *, int, int);
    // No separate body
    static void MoveTo(GameCore::Formation::Instance *, const GameCore::Map::Plot::Instance *);
    // XP2 declaration 0x26677e0
    static GameCore::Trade::Movement & GetInstance();
    // No separate body
    static const GameCore::Trade::Movement & Get();
    // XP2 declaration 0x2bfd3a0  stock game-access
    static GameCore::Trade::Movement & Edit();
    // XP2 declaration 0x2c10730
    int PathHeuristic(int iFromX, int iFromY, int iToX, int iToY, GameCore::FixedPoint cost);
protected:
    GameCore::Map::Instance * m_pkParent;  // offset 0x0
private:
    using MovementPathFinderPtr = std::__1::unique_ptr<GameCore::Trade::MovementPathFinder, std::__1::default_delete<GameCore::Trade::MovementPathFinder> >;
    using PathFinderArray = std::__1::vector<std::__1::unique_ptr<GameCore::Trade::MovementPathFinder, std::__1::default_delete<GameCore::Trade::MovementPathFinder> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Trade::MovementPathFinder, std::__1::default_delete<GameCore::Trade::MovementPathFinder> > > >;
protected:
    GameCore::Trade::Movement::PathFinderArray m_kPathFinders;  // offset 0x8
    uint m_uiMaxPathFinders;  // offset 0x20
    static GameCore::Trade::Movement ms_kInstance;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Trade::PathfinderCachingJob::WorkEntry
namespace GameCore::Trade {
struct PathfinderCachingJob::WorkEntry {
public:
    // XP2 declaration 0x2bfdc20
    WorkEntry();
    // XP2 declaration 0x2c04c10
    WorkEntry(const GameCore::Trade::PathfinderCachingJob::WorkEntry &);
    // XP2 declaration 0x2c04cd0
    WorkEntry(GameCore::Trade::PathfinderCachingJob::WorkEntry &&);
    GameCore::PlayerTypes m_eOriginPlayer;  // offset 0x0
    GameCore::PlotCoord m_kOrigin;  // offset 0x4
    GameCore::PlotCoord m_kDestination;  // offset 0xc
    GameCore::Trade::Edge * m_pkEdge;  // offset 0x18
};
}
#endif // XP2 scaffold
