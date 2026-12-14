#include "xp2/GameCore/Definition/UnitReplaceReplacementUnitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23256d0
const char * UnitReplaceReplacementUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23256d0: lea    rax,[rip+0xb333ff]        # 2e58ad6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22eb6>
    0x23256d7: ret
    */
    xp2::unimplemented(0x23256d0);
}

// XP2 pending 0x23256e0
void UnitReplaceReplacementUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitReplace * unitReplace, const GameCore::Definition::Unit * replacementUnitReference) {
    /* XP2 assembly
    0x23256e0: jmp    1f24980 <GameCore::Definition::UnitReplace::SetReplacementUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    xp2::unimplemented(0x23256e0);
}

} // namespace xp2::GameCore::Definition
