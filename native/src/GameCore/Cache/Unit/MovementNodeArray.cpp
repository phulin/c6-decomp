#include "GameCore/Cache/Unit/MovementNode.hpp"
#include "GameCore/Cache/Unit/MovementNodeArray.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2805f20
const GameCore::Cache::Unit::MovementNode * MovementNodeArray::GetTurnDest(int iTurn) const {
    uint i = size();
    if (i == 0) return nullptr;
    --i;

    const GameCore::Cache::Unit::MovementNode * pNode = &at(i);
    bool bMatchesTurn = pNode->m_iData2 == iTurn;
    if (i > 0) {
        do {
            --i;
            if (bMatchesTurn && at(i).m_iData2 > iTurn) break;
            pNode = &at(i);
            bMatchesTurn = pNode->m_iData2 == iTurn;
        } while (i != 0);
    }
    if (!bMatchesTurn) pNode = nullptr;
    return pNode;
}

} // namespace GameCore::Cache::Unit
