#include "GameCore/Cache/Unit/MovementNode.hpp"
#include "GameCore/Cache/Unit/MovementNodeArray.hpp"
#include "au/GameCore/Cache/Unit/MovementNodeArray.cpp.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2805f20
const GameCore::Cache::Unit::MovementNode * MovementNodeArray::GetTurnDest(int iTurn) const {
    for (uint i = size(); i-- > 0;) {
        const MovementNode& kNode = at(i);
        if (i == 0) {
            if (kNode.m_iData2 == iTurn)
                return &kNode;
            return nullptr;
        } else {
            if (kNode.m_iData2 == iTurn && at(i - 1).m_iData2 > iTurn)
                return &kNode;
        }
    }
    return nullptr;
}

} // namespace GameCore::Cache::Unit
