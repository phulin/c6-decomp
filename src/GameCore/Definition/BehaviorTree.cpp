#include "GameCore/Definition/BehaviorTree.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eaef0
void BehaviorTree::SetTreeName(const char* treeName) {
    m_TreeName = treeName ? treeName : "";
    m_TreeNameHash = treeName ? c6::initialization::MakeHash(treeName) : 0;
}

// Linux XP2 RVA 0x2222d90
BehaviorTree::BehaviorTree() = default;

// Linux XP2 RVA 0x2278b40
// Linux XP2 RVA 0x2278b70
BehaviorTree::~BehaviorTree() = default;

// XP2 pending 0x231ae60
void BehaviorTree::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ae60: ret
    */
    xp2::unimplemented(0x231ae60);
}

// Linux XP2 RVA 0x26e22b0
const char* BehaviorTree::GetTreeName() const {
    return m_TreeName.c_str();
}

} // namespace GameCore::Definition
