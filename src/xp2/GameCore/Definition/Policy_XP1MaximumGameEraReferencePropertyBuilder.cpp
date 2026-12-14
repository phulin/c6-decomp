#include "xp2/GameCore/Definition/Policy_XP1MaximumGameEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229ab50
const char * Policy_XP1MaximumGameEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229ab50: lea    rax,[rip+0xbb799c]        # 2e524f3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c8d3>
    0x229ab57: ret
    */
    xp2::unimplemented(0x229ab50);
}

// XP2 pending 0x229ab90
void Policy_XP1MaximumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy_XP1 * policy_XP1, const GameCore::Definition::Era * maximumGameEraReference) {
    /* XP2 assembly
    0x229ab90: jmp    1ea4310 <GameCore::Definition::Policy_XP1::SetMaximumGameEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x229ab90);
}

} // namespace xp2::GameCore::Definition
