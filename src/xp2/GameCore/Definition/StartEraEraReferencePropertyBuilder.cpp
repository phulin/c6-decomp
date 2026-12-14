#include "xp2/GameCore/Definition/StartEraEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23210c0
const char * StartEraEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23210c0: lea    rax,[rip+0xb3476c]        # 2e55833 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1fc13>
    0x23210c7: ret
    */
    xp2::unimplemented(0x23210c0);
}

// XP2 pending 0x23210d0
void StartEraEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartEra * startEra, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x23210d0: jmp    1f78860 <GameCore::Definition::StartEra::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x23210d0);
}

} // namespace xp2::GameCore::Definition
