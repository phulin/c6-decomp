#include "xp2/GameCore/Definition/Adjacent_AppealYieldChangeYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2282210
const char * Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282210: lea    rax,[rip+0xbc1f91]        # 2e441a8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe588>
    0x2282217: ret
    */
    xp2::unimplemented(0x2282210);
}

// XP2 pending 0x2282250
void Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacent_AppealYieldChange * adjacent_AppealYieldChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2282250: jmp    1ed1e40 <GameCore::Definition::Adjacent_AppealYieldChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x2282250);
}

} // namespace xp2::GameCore::Definition
