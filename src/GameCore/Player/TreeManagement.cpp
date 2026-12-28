#include "Types/Vector.inl"
#include "GameCore/Player/TreeManagement.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/TreeManagement.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba0aa0
TreeManagement::TreeManagement()
    : m_maxDepth(0), m_currentDepth(0) {}

// Linux XP2 RVA 0x2ba0ad0
void TreeManagement::CompleteItem(int item) {
    m_currentDepth = std::max(m_treeDepth[item], m_currentDepth);
}

// Linux XP2 RVA 0x2ba0af0
int TreeManagement::GetPercentThroughTree() const {
    if (!m_maxDepth) return 0;
    const int scaled = static_cast<int>(static_cast<unsigned int>(m_currentDepth) * 100u);
    return scaled / m_maxDepth;
}

} // namespace GameCore::Player

namespace GameCore::Player {


} // namespace GameCore::Player

namespace GameCore::Player {
TreeManagement::~TreeManagement() = default;
}
