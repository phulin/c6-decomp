#include "xp2/GameCore/Definition/CongressAiChangeYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228bba0
const char * CongressAiChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bba0: lea    rax,[rip+0xbbcff4]        # 2e48b9b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12f7b>
    0x228bba7: ret
    */
    xp2::unimplemented(0x228bba0);
}

// XP2 pending 0x228bbb0
void CongressAiChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x228bbb0: jmp    1e44850 <GameCore::Definition::CongressAiChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x228bbb0);
}

} // namespace xp2::GameCore::Definition
