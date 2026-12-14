#include "xp2/GameCore/Definition/AgendaTagRandomAgendaCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2282dd0
const char * AgendaTagRandomAgendaCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282dd0: lea    rax,[rip+0xbc188c]        # 2e44663 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xea43>
    0x2282dd7: ret
    */
    xp2::unimplemented(0x2282dd0);
}

// XP2 pending 0x2282e10
void AgendaTagRandomAgendaCollectionPropertyBuilder::AssignProperty(GameCore::Definition::AgendaTag * agendaTag, GameCore::Definition::AgendaReferenceCollection && randomAgendaCollection) {
    /* XP2 assembly
    0x2282e10: jmp    1e4a170 <GameCore::Definition::AgendaTag::SetRandomAgendaCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>&&)@plt>
    */
    xp2::unimplemented(0x2282e10);
}

} // namespace xp2::GameCore::Definition
