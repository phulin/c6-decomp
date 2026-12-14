#include "xp2/GameCore/Definition/RandomEventNaturalWonderReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229cef0
const char * RandomEventNaturalWonderReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229cef0: lea    rax,[rip+0xbb6e7b]        # 2e53d72 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e152>
    0x229cef7: ret
    */
    xp2::unimplemented(0x229cef0);
}

// XP2 pending 0x229cf00
void RandomEventNaturalWonderReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent * randomEvent, const GameCore::Definition::Feature * naturalWonderReference) {
    /* XP2 assembly
    0x229cf00: jmp    1e948b0 <GameCore::Definition::RandomEvent::SetNaturalWonderReference(GameCore::Definition::Feature const*)@plt>
    */
    xp2::unimplemented(0x229cf00);
}

} // namespace xp2::GameCore::Definition
