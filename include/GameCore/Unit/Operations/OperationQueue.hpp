#pragma once

#include "xp2/types.hpp"
#include "GameCore/Utilities/specializations/Queue.hpp"

namespace GameCore::Unit::Operations {

class OperationQueue : public GameCore::Utilities::Queue<xp2::Type<"GameCore::Unit::Operations::Node, 4">> {
public:
    // XP2 declaration 0x2c3ec00
    GameCore::Unit::Operations::OperationQueue & operator=(GameCore::Unit::Operations::OperationQueue &&);
    // XP2 declaration 0x2da6880
    OperationQueue();
};

} // namespace GameCore::Unit::Operations
