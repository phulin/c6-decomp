#pragma once

#include "xp2/types.hpp"
#include "GameCore/Utilities/queue.hpp"
#include "c6/skip_turn/skip_turn.hpp"

namespace GameCore::Unit::Operations {

class OperationQueue : public GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> {
public:
    // XP2 declaration 0x2c3ec00
    GameCore::Unit::Operations::OperationQueue & operator=(GameCore::Unit::Operations::OperationQueue &&);
    // XP2 declaration 0x2da6880
    OperationQueue();
};

} // namespace GameCore::Unit::Operations
