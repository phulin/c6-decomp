#include "xp2/GameCore/Definition/GreatWork_ValidSubTypeSlotReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2296960
const char * GreatWork_ValidSubTypeSlotReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296960: lea    rax,[rip+0xbb8027]        # 2e4e98e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18d6e>
    0x2296967: ret
    */
    xp2::unimplemented(0x2296960);
}

// XP2 pending 0x22969c0
void GreatWork_ValidSubTypeSlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork_ValidSubType * greatWork_ValidSubType, const GameCore::Definition::GreatWorkSlotType * slotReference) {
    /* XP2 assembly
    0x22969c0: jmp    1f911b0 <GameCore::Definition::GreatWork_ValidSubType::SetSlotReference(GameCore::Definition::GreatWorkSlotType const*)@plt>
    */
    xp2::unimplemented(0x22969c0);
}

} // namespace xp2::GameCore::Definition
