#include "xp2/GameCore/Definition/RandomAgendaInEraEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229c6d0
const char * RandomAgendaInEraEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c6d0: lea    rax,[rip+0xbb72b7]        # 2e5398e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1dd6e>
    0x229c6d7: ret
    */
    xp2::unimplemented(0x229c6d0);
}

// XP2 pending 0x229c6e0
void RandomAgendaInEraEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x229c6e0: jmp    1eeb1c0 <GameCore::Definition::RandomAgendaInEra::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x229c6e0);
}

} // namespace xp2::GameCore::Definition
