#include "GameCore/City/BuildQueueNode.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28608a0
void BuildQueueNode::Destruct() {
    delete this; // XP2 deleting destructor, only for individually allocated nodes.
}

} // namespace GameCore::City
