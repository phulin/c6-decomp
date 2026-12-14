#include "xp2/GameCore/Definition/RandomAgendaAgendaReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229bea0
const char * RandomAgendaAgendaReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229bea0: lea    rax,[rip+0xbb761f]        # 2e534c6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d8a6>
    0x229bea7: ret
    */
    xp2::unimplemented(0x229bea0);
}

// XP2 pending 0x229bed0
void RandomAgendaAgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgenda * randomAgenda, const GameCore::Definition::Agenda * agendaReference) {
    /* XP2 assembly
    0x229bed0: jmp    1f5e1b0 <GameCore::Definition::RandomAgenda::SetAgendaReference(GameCore::Definition::Agenda const*)@plt>
    */
    xp2::unimplemented(0x229bed0);
}

} // namespace xp2::GameCore::Definition
