#include "GameCore/Unit/MovementNodeArray.hpp"
#include "GameCore/Unit/MovementNode.hpp"
#include "au/GameCore/Unit/MovementNodeArray.cpp.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x26aec30
const MovementNode* MovementNodeArray::GetTurnDest(int iTurn) const {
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

} // namespace GameCore::Unit
