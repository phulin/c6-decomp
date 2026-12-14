#include "GameCore/Definition/BoostHandlerBoostTypeReferencePropertyBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2284560
const char * BoostHandlerBoostTypeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284560: lea    rax,[rip+0xbc15ab]        # 2e45b12 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfef2>
    0x2284567: ret
    */
    xp2::unimplemented(0x2284560);
}

// XP2 pending 0x2284590
void BoostHandlerBoostTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BoostHandler * boostHandler, const GameCore::Definition::BoostName * boostTypeReference) {
    /* XP2 assembly
    0x2284590: jmp    1ef63e0 <GameCore::Definition::BoostHandler::SetBoostTypeReference(GameCore::Definition::BoostName const*)@plt>
    */
    xp2::unimplemented(0x2284590);
}

} // namespace GameCore::Definition
