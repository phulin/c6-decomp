#include "xp2/GameCore/Definition/DiplomaticActionValidStatesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228bce0
const char * DiplomaticActionValidStatesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bce0: lea    rax,[rip+0xbbd279]        # 2e48f60 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13340>
    0x228bce7: ret
    */
    xp2::unimplemented(0x228bce0);
}

// XP2 pending 0x228bd70
void DiplomaticActionValidStatesPropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, GameCore::Definition::DiplomaticStateReferenceCollection && validStates) {
    /* XP2 assembly
    0x228bd70: jmp    1e70670 <GameCore::Definition::DiplomaticAction::SetValidStates(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>&&)@plt>
    */
    xp2::unimplemented(0x228bd70);
}

} // namespace xp2::GameCore::Definition
