#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::TreeManagement
namespace GameCore::Player {
class TreeManagement {
public:
    // XP2 declaration 0x2ba0aa0
    TreeManagement();
    // XP2 declaration 0x2ba0ac0
    ~TreeManagement();
    // XP2 declaration 0x2ba0ad0
    void CompleteItem(int item);
    // XP2 declaration 0x2ba0af0
    int GetPercentThroughTree() const;
    // XP2 declaration 0x2ba0a40
    AutoVariableString toString() const;
private:
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_treeDepth;  // offset 0x0
    int m_maxDepth;  // offset 0x18
    int m_currentDepth;  // offset 0x1c
};
}
#endif // XP2 scaffold
