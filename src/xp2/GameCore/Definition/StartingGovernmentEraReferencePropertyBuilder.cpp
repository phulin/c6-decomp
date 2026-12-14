#include "xp2/GameCore/Definition/StartingGovernmentEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23212d0
const char * StartingGovernmentEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23212d0: lea    rax,[rip+0xb34bc0]        # 2e55e97 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20277>
    0x23212d7: ret
    */
    xp2::unimplemented(0x23212d0);
}

// XP2 pending 0x23212e0
void StartingGovernmentEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingGovernment * startingGovernment, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x23212e0: jmp    1f281e0 <GameCore::Definition::StartingGovernment::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x23212e0);
}

} // namespace xp2::GameCore::Definition
