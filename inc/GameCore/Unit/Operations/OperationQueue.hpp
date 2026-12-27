#pragma once

#include "Libraries.hpp"

#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Utilities/Queue.hpp"

namespace GameCore::Unit::Operations {

class OperationQueue : public GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> {
public:
    // XP2 declaration 0x2da6880
    OperationQueue() = default;
};

} // namespace GameCore::Unit::Operations
