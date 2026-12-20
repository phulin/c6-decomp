#pragma once

#include "Simulation/AiIndices/PseudoYieldIndices.hpp"
#include "Simulation/AiIndices/DiplomacyIndices.hpp"
#include "Simulation/AiIndices/AiEventIndices.hpp"
#include "Simulation/AiIndices/SettlementIndices.hpp"
#include "Simulation/AiIndices/TacticalIndices.hpp"

#include <vector>

namespace GameCore::AI::BehaviorTree { enum class NODE_TYPE : int; }

namespace GameCore {
enum class UnitTypes : int;
enum class RouteTypes : int;
}

namespace Simulation {

// XP2 stores these in GameCore and GameCore::AI globals. Each active game
// owns its own set so switching sessions also switches definition indices.
struct AiIndices {
    std::vector<GameCore::AI::BehaviorTree::NODE_TYPE> behavior_tree_nodes;
    PseudoYieldIndices pseudo_yields;
    DiplomacyIndices diplomacy;
    GameCore::UnitTypes UNIT_BUILDER{-1};
    AiEventIndices events;
    SettlementIndices settlement;
    TacticalIndices tactics;
    GameCore::RouteTypes ROUTE_RAILROAD{-1};
};

} // namespace Simulation
