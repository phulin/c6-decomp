#include "xp2/GameCore/Definition/StartingCivicEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23212a0
const char * StartingCivicEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23212a0: lea    rax,[rip+0xb34b68]        # 2e55e0f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x201ef>
    0x23212a7: ret
    */
    xp2::unimplemented(0x23212a0);
}

// XP2 pending 0x23212b0
void StartingCivicEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingCivic * startingCivic, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x23212b0: jmp    1f88960 <GameCore::Definition::StartingCivic::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x23212b0);
}

} // namespace xp2::GameCore::Definition
