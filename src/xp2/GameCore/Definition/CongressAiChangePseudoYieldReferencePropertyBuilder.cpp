#include "xp2/GameCore/Definition/CongressAiChangePseudoYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228bb40
const char * CongressAiChangePseudoYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bb40: lea    rax,[rip+0xbbcf09]        # 2e48a50 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12e30>
    0x228bb47: ret
    */
    xp2::unimplemented(0x228bb40);
}

// XP2 pending 0x228bb50
void CongressAiChangePseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::PseudoYield * pseudoYieldReference) {
    /* XP2 assembly
    0x228bb50: jmp    1eb8bc0 <GameCore::Definition::CongressAiChange::SetPseudoYieldReference(GameCore::Definition::PseudoYield const*)@plt>
    */
    xp2::unimplemented(0x228bb50);
}

} // namespace xp2::GameCore::Definition
