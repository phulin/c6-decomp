#include "xp2/GameCore/Definition/DiplomaticStartStateDiplomaticStateReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228c0f0
const char * DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c0f0: lea    rax,[rip+0xbbd0c5]        # 2e491bc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1359c>
    0x228c0f7: ret
    */
    xp2::unimplemented(0x228c0f0);
}

// XP2 pending 0x228c120
void DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::DiplomaticState * diplomaticStateReference) {
    /* XP2 assembly
    0x228c120: jmp    1ea9940 <GameCore::Definition::DiplomaticStartState::SetDiplomaticStateReference(GameCore::Definition::DiplomaticState const*)@plt>
    */
    xp2::unimplemented(0x228c120);
}

} // namespace xp2::GameCore::Definition
