#include "xp2/GameCore/Definition/DiplomaticStateTransitionsOutPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228c590
const char * DiplomaticStateTransitionsOutPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c590: lea    rax,[rip+0xbbcee4]        # 2e4947b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1385b>
    0x228c597: ret
    */
    xp2::unimplemented(0x228c590);
}

// XP2 pending 0x228c620
void DiplomaticStateTransitionsOutPropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateTransitionReferenceCollection && transitionsOut) {
    /* XP2 assembly
    0x228c620: jmp    1edc8e0 <GameCore::Definition::DiplomaticState::SetTransitionsOut(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>&&)@plt>
    */
    xp2::unimplemented(0x228c620);
}

} // namespace xp2::GameCore::Definition
