#include "xp2/GameCore/Definition/RandomAgenda_XP2AgendaReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229c730
const char * RandomAgenda_XP2AgendaReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c730: lea    rax,[rip+0xbb738d]        # 2e53ac4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1dea4>
    0x229c737: ret
    */
    xp2::unimplemented(0x229c730);
}

// XP2 pending 0x229c770
void RandomAgenda_XP2AgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgenda_XP2 * randomAgenda_XP2, const GameCore::Definition::Agenda * agendaReference) {
    /* XP2 assembly
    0x229c770: jmp    1e12b00 <GameCore::Definition::RandomAgenda_XP2::SetAgendaReference(GameCore::Definition::Agenda const*)@plt>
    */
    xp2::unimplemented(0x229c770);
}

} // namespace xp2::GameCore::Definition
