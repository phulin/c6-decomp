#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
namespace GameCore::Unit {
inline const MovementNode* MovementNodeArray::GetTurnDest(int iTurn) const {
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
}
