#include "xp2/GameCore/Definition/GreatWorkEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2296470
const char * GreatWorkEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296470: lea    rax,[rip+0xbb7f80]        # 2e4e3f7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x187d7>
    0x2296477: ret
    */
    xp2::unimplemented(0x2296470);
}

// XP2 pending 0x2296480
void GreatWorkEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2296480: jmp    1f0cfc0 <GameCore::Definition::GreatWork::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x2296480);
}

} // namespace xp2::GameCore::Definition
