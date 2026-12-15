#include "GameCore/Player/TreeManagement.hpp"

// XP2 test 0x2ba0a40 TreeManagement::toString

#include <limits>
#include <stdexcept>

namespace GameCore::Player {

struct TreeManagementTest {
    static void Check() {
        TreeManagement tree;
        if (!tree.m_treeDepth.empty() || tree.m_currentDepth || tree.GetPercentThroughTree())
            throw std::runtime_error("initial tree state");
        // Neither current player archive contains a depth table. Supply the
        // native fields directly to exercise the standalone operations.
        for (int depth : {-1, 2, 1, 3, 4, std::numeric_limits<int>::max()})
            tree.m_treeDepth.push_back(depth);
        tree.CompleteItem(0);
        tree.m_maxDepth = 3;
        if (tree.GetPercentThroughTree()) throw std::runtime_error("negative depth advanced tree");
        tree.CompleteItem(1);
        tree.CompleteItem(2);
        tree.CompleteItem(1);
        if (tree.GetPercentThroughTree() != 66) throw std::runtime_error("maximum and truncation");
        tree.CompleteItem(3);
        if (tree.GetPercentThroughTree() != 100) throw std::runtime_error("completed tree");
        tree.CompleteItem(4);
        if (tree.GetPercentThroughTree() != 133) throw std::runtime_error("unexpected percent cap");
        tree.CompleteItem(5);
        if (tree.GetPercentThroughTree() != -33) throw std::runtime_error("32-bit product then signed divide");
        tree.m_maxDepth = 0;
        if (tree.GetPercentThroughTree()) throw std::runtime_error("zero maximum with progress");
    }
};

} // namespace GameCore::Player

void CheckTreeManagement() {
    GameCore::Player::TreeManagementTest::Check();
}
