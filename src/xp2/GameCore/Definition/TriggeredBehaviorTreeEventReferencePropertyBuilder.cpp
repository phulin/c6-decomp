#include "xp2/GameCore/Definition/TriggeredBehaviorTreeEventReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2323680
const char * TriggeredBehaviorTreeEventReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323680: lea    rax,[rip+0xb33c78]        # 2e572ff <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x216df>
    0x2323687: ret
    */
    xp2::unimplemented(0x2323680);
}

// XP2 pending 0x23236e0
void TriggeredBehaviorTreeEventReferencePropertyBuilder::AssignProperty(GameCore::Definition::TriggeredBehaviorTree * triggeredBehaviorTree, const GameCore::Definition::AiEvent * eventReference) {
    /* XP2 assembly
    0x23236e0: jmp    1ed2790 <GameCore::Definition::TriggeredBehaviorTree::SetEventReference(GameCore::Definition::AiEvent const*)@plt>
    */
    xp2::unimplemented(0x23236e0);
}

} // namespace xp2::GameCore::Definition
