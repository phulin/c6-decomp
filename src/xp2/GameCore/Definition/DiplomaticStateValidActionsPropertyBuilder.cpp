#include "xp2/GameCore/Definition/DiplomaticStateValidActionsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228c910
const char * DiplomaticStateValidActionsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c910: lea    rax,[rip+0xbbcc04]        # 2e4951b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x138fb>
    0x228c917: ret
    */
    xp2::unimplemented(0x228c910);
}

// XP2 pending 0x228c920
void DiplomaticStateValidActionsPropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateActionReferenceCollection && validActions) {
    /* XP2 assembly
    0x228c920: jmp    1e01e90 <GameCore::Definition::DiplomaticState::SetValidActions(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>&&)@plt>
    */
    xp2::unimplemented(0x228c920);
}

} // namespace xp2::GameCore::Definition
