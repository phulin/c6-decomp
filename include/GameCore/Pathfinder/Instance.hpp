#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "Simulation/Movement/PathCallbacks.hpp"
#include "Simulation/Movement/PathSearch.hpp"

#include <cstdint>
#include <functional>
#include <list>
#include <mutex>
#include <vector>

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
                              std::uint32_t flags, bool reuse);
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
    ~TwoLayer() override;
};

} // namespace GameCore::Pathfinder
