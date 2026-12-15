#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Player {

class TreeManagement {
public:
    // XP2 declaration 0x2ba0a40
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    TreeManagement();
    ~TreeManagement();
    void CompleteItem(int item);
    int GetPercentThroughTree() const;
private:
    friend struct TreeManagementTest;
    Types::Vector<int, Types::LinearAlloc::Default<1, 0>> m_treeDepth;  // 0x0
    int m_maxDepth;  // 0x18
    int m_currentDepth;  // 0x1c
};

} // namespace GameCore::Player
