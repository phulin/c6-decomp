#include "xp2/GameCore/Definition/PolicySlotReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229ab20
const char * PolicySlotReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229ab20: lea    rax,[rip+0xbb7925]        # 2e5244c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c82c>
    0x229ab27: ret
    */
    xp2::unimplemented(0x229ab20);
}

// XP2 pending 0x229ab30
void PolicySlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::GovernmentSlot * slotReference) {
    /* XP2 assembly
    0x229ab30: jmp    1f96a00 <GameCore::Definition::Policy::SetSlotReference(GameCore::Definition::GovernmentSlot const*)@plt>
    */
    xp2::unimplemented(0x229ab30);
}

} // namespace xp2::GameCore::Definition
