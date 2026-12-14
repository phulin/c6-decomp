#include "xp2/GameCore/Definition/CivicEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2288410
const char * CivicEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2288410: lea    rax,[rip+0xbbf665]        # 2e47a7c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11e5c>
    0x2288417: ret
    */
    xp2::unimplemented(0x2288410);
}

// XP2 pending 0x2288420
void CivicEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Civic * civic, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2288420: jmp    1f56630 <GameCore::Definition::Civic::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x2288420);
}

} // namespace xp2::GameCore::Definition
