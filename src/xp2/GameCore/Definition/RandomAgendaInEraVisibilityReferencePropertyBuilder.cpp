#include "xp2/GameCore/Definition/RandomAgendaInEraVisibilityReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229c700
const char * RandomAgendaInEraVisibilityReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c700: lea    rax,[rip+0xbb7317]        # 2e53a1e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ddfe>
    0x229c707: ret
    */
    xp2::unimplemented(0x229c700);
}

// XP2 pending 0x229c710
void RandomAgendaInEraVisibilityReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, const GameCore::Definition::Visibility * visibilityReference) {
    /* XP2 assembly
    0x229c710: jmp    1f382f0 <GameCore::Definition::RandomAgendaInEra::SetVisibilityReference(GameCore::Definition::Visibility const*)@plt>
    */
    xp2::unimplemented(0x229c710);
}

} // namespace xp2::GameCore::Definition
