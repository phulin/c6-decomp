#include "xp2/GameCore/Definition/CongressAiChangeDiscussionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228bae0
const char * CongressAiChangeDiscussionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bae0: lea    rax,[rip+0xbbcec5]        # 2e489ac <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12d8c>
    0x228bae7: ret
    */
    xp2::unimplemented(0x228bae0);
}

// XP2 pending 0x228bb20
void CongressAiChangeDiscussionReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Discussion * discussionReference) {
    /* XP2 assembly
    0x228bb20: jmp    1f33230 <GameCore::Definition::CongressAiChange::SetDiscussionReference(GameCore::Definition::Discussion const*)@plt>
    */
    xp2::unimplemented(0x228bb20);
}

} // namespace xp2::GameCore::Definition
