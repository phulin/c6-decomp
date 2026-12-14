#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Utilities/Queue.hpp"

namespace xp2::GameCore::Unit::Operations {

class OperationQueue : public GameCore::Utilities::Queue<xp2::Type<"GameCore::Unit::Operations::Node, 4">> {
public:
    // XP2 declaration 0x2c3ec00
    GameCore::Unit::Operations::OperationQueue & operator=(GameCore::Unit::Operations::OperationQueue &&);
    // XP2 declaration 0x2da6880
    OperationQueue();
};

} // namespace xp2::GameCore::Unit::Operations
