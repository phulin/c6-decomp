#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class TreeManagement {
public:
    // XP2 declaration 0x2ba0a40
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2ba0aa0
    TreeManagement();
    // XP2 declaration 0x2ba0ac0
    ~TreeManagement();
    // XP2 declaration 0x2ba0ad0
    void CompleteItem(int item);
    // XP2 declaration 0x2ba0af0
    int GetPercentThroughTree() const;
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_treeDepth;  // 0x0
    int m_maxDepth;  // 0x18
    int m_currentDepth;  // 0x1c
};

} // namespace GameCore::Player
