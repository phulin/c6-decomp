#include "xp2/GameCore/Definition/RandomAgendaInEraAgendaTagCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229c670
const char * RandomAgendaInEraAgendaTagCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c670: lea    rax,[rip+0xbb7210]        # 2e53887 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1dc67>
    0x229c677: ret
    */
    xp2::unimplemented(0x229c670);
}

// XP2 pending 0x229c6b0
void RandomAgendaInEraAgendaTagCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection) {
    /* XP2 assembly
    0x229c6b0: jmp    1f06910 <GameCore::Definition::RandomAgendaInEra::SetAgendaTagCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>&&)@plt>
    */
    xp2::unimplemented(0x229c6b0);
}

} // namespace xp2::GameCore::Definition
