#include "GameCore/Cache/Unit/MovementNode.hpp"
#include "GameCore/Cache/Unit/MovementNodeArray.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2805f20
const GameCore::Cache::Unit::MovementNode * MovementNodeArray::GetTurnDest(int iTurn) const {
    for (uint i = size(); i > 0; --i) {
        const auto& node = at(i - 1);
        if (node.m_iData2 == iTurn && (i == 1 || at(i - 2).m_iData2 > iTurn)) return &node;
    }
    return nullptr;
}

} // namespace GameCore::Cache::Unit
