#include "xp2/GameCore/Definition/TriggeredBehaviorTreeTreeReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2323710
const char * TriggeredBehaviorTreeTreeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323710: lea    rax,[rip+0xb33c82]        # 2e57399 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21779>
    0x2323717: ret
    */
    xp2::unimplemented(0x2323710);
}

// XP2 pending 0x2323770
void TriggeredBehaviorTreeTreeReferencePropertyBuilder::AssignProperty(GameCore::Definition::TriggeredBehaviorTree * triggeredBehaviorTree, const GameCore::Definition::BehaviorTree * treeReference) {
    /* XP2 assembly
    0x2323770: jmp    1f82be0 <GameCore::Definition::TriggeredBehaviorTree::SetTreeReference(GameCore::Definition::BehaviorTree const*)@plt>
    */
    xp2::unimplemented(0x2323770);
}

} // namespace xp2::GameCore::Definition
