#include "xp2/GameCore/Definition/RandomAgendaForCivicAgendaTagCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229c210
const char * RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c210: lea    rax,[rip+0xbb7418]        # 2e5362f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1da0f>
    0x229c217: ret
    */
    xp2::unimplemented(0x229c210);
}

// XP2 pending 0x229c2d0
void RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection) {
    /* XP2 assembly
    0x229c2d0: jmp    1fb4af0 <GameCore::Definition::RandomAgendaForCivic::SetAgendaTagCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>&&)@plt>
    */
    xp2::unimplemented(0x229c2d0);
}

} // namespace xp2::GameCore::Definition
