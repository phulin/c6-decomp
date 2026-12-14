#include "xp2/GameCore/Definition/BehaviorTreeTriggerCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2283d00
const char * BehaviorTreeTriggerCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2283d00: lea    rax,[rip+0xbc1426]        # 2e4512d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf50d>
    0x2283d07: ret
    */
    xp2::unimplemented(0x2283d00);
}

// XP2 pending 0x2283d70
void BehaviorTreeTriggerCollectionPropertyBuilder::AssignProperty(GameCore::Definition::BehaviorTree * behaviorTree, GameCore::Definition::TriggeredBehaviorTreeReferenceCollection && triggerCollection) {
    /* XP2 assembly
    0x2283d70: jmp    1f02fa0 <GameCore::Definition::BehaviorTree::SetTriggerCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>&&)@plt>
    */
    xp2::unimplemented(0x2283d70);
}

} // namespace xp2::GameCore::Definition
