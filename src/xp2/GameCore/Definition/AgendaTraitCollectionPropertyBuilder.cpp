#include "xp2/GameCore/Definition/AgendaTraitCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2282960
const char * AgendaTraitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282960: lea    rax,[rip+0xbc1afa]        # 2e44461 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe841>
    0x2282967: ret
    */
    xp2::unimplemented(0x2282960);
}

// XP2 pending 0x22829f0
void AgendaTraitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::TraitReferenceCollection && traitCollection) {
    /* XP2 assembly
    0x22829f0: jmp    1f1cef0 <GameCore::Definition::Agenda::SetTraitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>&&)@plt>
    */
    xp2::unimplemented(0x22829f0);
}

} // namespace xp2::GameCore::Definition
