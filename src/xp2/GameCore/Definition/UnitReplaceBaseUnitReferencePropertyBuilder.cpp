#include "xp2/GameCore/Definition/UnitReplaceBaseUnitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23256a0
const char * UnitReplaceBaseUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23256a0: lea    rax,[rip+0xb3339a]        # 2e58a41 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22e21>
    0x23256a7: ret
    */
    xp2::unimplemented(0x23256a0);
}

// XP2 pending 0x23256b0
void UnitReplaceBaseUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitReplace * unitReplace, const GameCore::Definition::Unit * baseUnitReference) {
    /* XP2 assembly
    0x23256b0: jmp    1ea2b30 <GameCore::Definition::UnitReplace::SetBaseUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    xp2::unimplemented(0x23256b0);
}

} // namespace xp2::GameCore::Definition
