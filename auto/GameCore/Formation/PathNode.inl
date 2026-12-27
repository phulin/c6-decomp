#pragma once
#include "GameCore/Formation/PathNode.hpp"
namespace GameCore::Formation {
inline int PathNode::GetTurn() const {
    return m_iData2;
}
}
