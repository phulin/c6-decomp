#include "xp2/GameCore/Definition/BarbarianTribeNameTribeTypeReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2283b70
const char * BarbarianTribeNameTribeTypeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2283b70: lea    rax,[rip+0xbc139d]        # 2e44f14 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf2f4>
    0x2283b77: ret
    */
    xp2::unimplemented(0x2283b70);
}

// XP2 pending 0x2283bd0
void BarbarianTribeNameTribeTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribeName * barbarianTribeName, const GameCore::Definition::BarbarianTribe * tribeTypeReference) {
    /* XP2 assembly
    0x2283bd0: jmp    1f210b0 <GameCore::Definition::BarbarianTribeName::SetTribeTypeReference(GameCore::Definition::BarbarianTribe const*)@plt>
    */
    xp2::unimplemented(0x2283bd0);
}

} // namespace xp2::GameCore::Definition
