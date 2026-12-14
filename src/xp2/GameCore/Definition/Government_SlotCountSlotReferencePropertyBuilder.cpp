#include "xp2/GameCore/Definition/Government_SlotCountSlotReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2294e70
const char * Government_SlotCountSlotReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294e70: lea    rax,[rip+0xbb8519]        # 2e4d390 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17770>
    0x2294e77: ret
    */
    xp2::unimplemented(0x2294e70);
}

// XP2 pending 0x2294ed0
void Government_SlotCountSlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government_SlotCount * government_SlotCount, const GameCore::Definition::GovernmentSlot * slotReference) {
    /* XP2 assembly
    0x2294ed0: jmp    1f32a30 <GameCore::Definition::Government_SlotCount::SetSlotReference(GameCore::Definition::GovernmentSlot const*)@plt>
    */
    xp2::unimplemented(0x2294ed0);
}

} // namespace xp2::GameCore::Definition
