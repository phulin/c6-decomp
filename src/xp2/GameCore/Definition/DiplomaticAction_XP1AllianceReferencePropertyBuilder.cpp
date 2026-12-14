#include "xp2/GameCore/Definition/DiplomaticAction_XP1AllianceReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228c060
const char * DiplomaticAction_XP1AllianceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c060: lea    rax,[rip+0xbbcfed]        # 2e49054 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13434>
    0x228c067: ret
    */
    xp2::unimplemented(0x228c060);
}

// XP2 pending 0x228c0a0
void DiplomaticAction_XP1AllianceReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * diplomaticAction_XP1, const GameCore::Definition::Alliance * allianceReference) {
    /* XP2 assembly
    0x228c0a0: jmp    1ee5530 <GameCore::Definition::DiplomaticAction_XP1::SetAllianceReference(GameCore::Definition::Alliance const*)@plt>
    */
    xp2::unimplemented(0x228c0a0);
}

} // namespace xp2::GameCore::Definition
