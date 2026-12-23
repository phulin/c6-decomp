#include "GameCore/Unit/MovementNodeArray.hpp"
#include "GameCore/Unit/MovementNode.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x26aec30
const MovementNode* MovementNodeArray::GetTurnDest(int iTurn) const {
    const auto count = size();
    if (!count) return nullptr;

    auto i = count - 1;
    const MovementNode* node = &at(i);
    bool found = node->m_iData2 == iTurn;
    while (i) {
        --i;
        if (found && at(i).m_iData2 > iTurn) return node;
        node = &at(i);
        found = node->m_iData2 == iTurn;
    }
    return found ? node : nullptr;
}

} // namespace GameCore::Unit
