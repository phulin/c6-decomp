#include "xp2/GameCore/Definition/ExclusiveAgendaAgendaTwoReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2292960
const char * ExclusiveAgendaAgendaTwoReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2292960: lea    rax,[rip+0xbb97a5]        # 2e4c10c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x164ec>
    0x2292967: ret
    */
    xp2::unimplemented(0x2292960);
}

// XP2 pending 0x2292970
void ExclusiveAgendaAgendaTwoReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExclusiveAgenda * exclusiveAgenda, const GameCore::Definition::Agenda * agendaTwoReference) {
    /* XP2 assembly
    0x2292970: jmp    1e74340 <GameCore::Definition::ExclusiveAgenda::SetAgendaTwoReference(GameCore::Definition::Agenda const*)@plt>
    */
    xp2::unimplemented(0x2292970);
}

} // namespace xp2::GameCore::Definition
