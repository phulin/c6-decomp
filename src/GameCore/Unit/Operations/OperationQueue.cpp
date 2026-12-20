#include "GameCore/Unit/Operations/OperationQueue.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2c3ec00
OperationQueue& OperationQueue::operator=(OperationQueue&&) = default;

// Linux XP2 RVA 0x2da6880
OperationQueue::OperationQueue() = default;

} // namespace GameCore::Unit::Operations
