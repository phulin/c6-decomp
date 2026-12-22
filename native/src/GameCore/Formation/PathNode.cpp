#include "GameCore/Formation/PathNode.hpp"

namespace GameCore::Formation {

// Linux XP2 RVA 0x2da4de0
int PathNode::GetTurn() const {
    return m_iData2;
}

} // namespace GameCore::Formation
