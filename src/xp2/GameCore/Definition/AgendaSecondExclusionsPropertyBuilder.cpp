#include "xp2/GameCore/Definition/AgendaSecondExclusionsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2282930
const char * AgendaSecondExclusionsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282930: lea    rax,[rip+0xbc1a63]        # 2e4439a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe77a>
    0x2282937: ret
    */
    xp2::unimplemented(0x2282930);
}

// XP2 pending 0x2282940
void AgendaSecondExclusionsPropertyBuilder::AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && secondExclusions) {
    /* XP2 assembly
    0x2282940: jmp    1f7ef20 <GameCore::Definition::Agenda::SetSecondExclusions(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>&&)@plt>
    */
    xp2::unimplemented(0x2282940);
}

} // namespace xp2::GameCore::Definition
