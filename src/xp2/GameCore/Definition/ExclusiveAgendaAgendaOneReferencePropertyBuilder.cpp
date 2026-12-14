#include "xp2/GameCore/Definition/ExclusiveAgendaAgendaOneReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2292900
const char * ExclusiveAgendaAgendaOneReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2292900: lea    rax,[rip+0xbb976f]        # 2e4c076 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16456>
    0x2292907: ret
    */
    xp2::unimplemented(0x2292900);
}

// XP2 pending 0x2292940
void ExclusiveAgendaAgendaOneReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExclusiveAgenda * exclusiveAgenda, const GameCore::Definition::Agenda * agendaOneReference) {
    /* XP2 assembly
    0x2292940: jmp    1f227f0 <GameCore::Definition::ExclusiveAgenda::SetAgendaOneReference(GameCore::Definition::Agenda const*)@plt>
    */
    xp2::unimplemented(0x2292940);
}

} // namespace xp2::GameCore::Definition
