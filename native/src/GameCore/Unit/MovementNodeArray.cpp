#include "GameCore/Unit/MovementNodeArray.hpp"
#include "GameCore/Unit/MovementNode.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x26aec30
const MovementNode* MovementNodeArray::GetTurnDest(int iTurn) const {
    for (auto i = size(); i > 0; --i) {
        const auto& node = at(i - 1);
        if (node.m_iData2 == iTurn && (i == 1 || at(i - 2).m_iData2 > iTurn)) return &node;
    }
    return nullptr;
}

} // namespace GameCore::Unit
