#include "xp2/GameCore/Definition/RandomAgendaForCivicVisibilityReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229c5e0
const char * RandomAgendaForCivicVisibilityReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c5e0: lea    rax,[rip+0xbb71f7]        # 2e537de <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1dbbe>
    0x229c5e7: ret
    */
    xp2::unimplemented(0x229c5e0);
}

// XP2 pending 0x229c640
void RandomAgendaForCivicVisibilityReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, const GameCore::Definition::Visibility * visibilityReference) {
    /* XP2 assembly
    0x229c640: jmp    1e999a0 <GameCore::Definition::RandomAgendaForCivic::SetVisibilityReference(GameCore::Definition::Visibility const*)@plt>
    */
    xp2::unimplemented(0x229c640);
}

} // namespace xp2::GameCore::Definition
