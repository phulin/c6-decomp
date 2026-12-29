#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Tree.h"
namespace GameCore::Player {
inline void TreeManagement::CompleteItem(int item) {
    m_currentDepth = std::max(m_treeDepth[item], m_currentDepth);
}
}
namespace GameCore::Player {
inline int TreeManagement::GetPercentThroughTree() const {
    if (!m_maxDepth) return 0;
    const int scaled = static_cast<int>(static_cast<unsigned int>(m_currentDepth) * 100u);
    return scaled / m_maxDepth;
}
}
