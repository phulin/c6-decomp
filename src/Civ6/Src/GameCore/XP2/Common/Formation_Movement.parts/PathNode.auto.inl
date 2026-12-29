#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
namespace GameCore::Formation {
inline int PathNode::GetTurn() const {
    return m_iData2;
}
}
