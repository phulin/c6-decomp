#pragma once

#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Trade/Movement.hpp"

#include <array>
#include <mutex>
#include <set>
#include <thread>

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

} // namespace GameCore::Trade
