#include "xp2/GameCore/Definition/CongressAiChangeResolutionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228bb70
const char * CongressAiChangeResolutionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bb70: lea    rax,[rip+0xbbcf80]        # 2e48af7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12ed7>
    0x228bb77: ret
    */
    xp2::unimplemented(0x228bb70);
}

// XP2 pending 0x228bb80
void CongressAiChangeResolutionReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Resolution * resolutionReference) {
    /* XP2 assembly
    0x228bb80: jmp    1f0d500 <GameCore::Definition::CongressAiChange::SetResolutionReference(GameCore::Definition::Resolution const*)@plt>
    */
    xp2::unimplemented(0x228bb80);
}

} // namespace xp2::GameCore::Definition
