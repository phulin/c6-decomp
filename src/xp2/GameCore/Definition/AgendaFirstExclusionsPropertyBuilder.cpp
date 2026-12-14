#include "xp2/GameCore/Definition/AgendaFirstExclusionsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2282270
const char * AgendaFirstExclusionsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282270: lea    rax,[rip+0xbc1fd0]        # 2e44247 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe627>
    0x2282277: ret
    */
    xp2::unimplemented(0x2282270);
}

// XP2 pending 0x22822d0
void AgendaFirstExclusionsPropertyBuilder::AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && firstExclusions) {
    /* XP2 assembly
    0x22822d0: jmp    1f194d0 <GameCore::Definition::Agenda::SetFirstExclusions(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>&&)@plt>
    */
    xp2::unimplemented(0x22822d0);
}

} // namespace xp2::GameCore::Definition
