#include "xp2/GameCore/Definition/Policy_XP1MinimumGameEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229abb0
const char * Policy_XP1MinimumGameEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229abb0: lea    rax,[rip+0xbb79cd]        # 2e52584 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c964>
    0x229abb7: ret
    */
    xp2::unimplemented(0x229abb0);
}

// XP2 pending 0x229abc0
void Policy_XP1MinimumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy_XP1 * policy_XP1, const GameCore::Definition::Era * minimumGameEraReference) {
    /* XP2 assembly
    0x229abc0: jmp    1e2b8e0 <GameCore::Definition::Policy_XP1::SetMinimumGameEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x229abc0);
}

} // namespace xp2::GameCore::Definition
