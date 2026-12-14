#include "xp2/GameCore/Definition/AgendaRandomAgendaCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22825b0
const char * AgendaRandomAgendaCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22825b0: lea    rax,[rip+0xbc1d57]        # 2e4430e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe6ee>
    0x22825b7: ret
    */
    xp2::unimplemented(0x22825b0);
}

// XP2 pending 0x2282640
void AgendaRandomAgendaCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection) {
    /* XP2 assembly
    0x2282640: jmp    1f6ffa0 <GameCore::Definition::Agenda::SetRandomAgendaCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>&&)@plt>
    */
    xp2::unimplemented(0x2282640);
}

} // namespace xp2::GameCore::Definition
