#include "xp2/GameCore/Definition/GovernmentPolicyToUnlockReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2294d40
const char * GovernmentPolicyToUnlockReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294d40: lea    rax,[rip+0xbb8355]        # 2e4d09c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1747c>
    0x2294d47: ret
    */
    xp2::unimplemented(0x2294d40);
}

// XP2 pending 0x2294d50
void GovernmentPolicyToUnlockReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government * government, const GameCore::Definition::Policy * policyToUnlockReference) {
    /* XP2 assembly
    0x2294d50: jmp    1e8fdc0 <GameCore::Definition::Government::SetPolicyToUnlockReference(GameCore::Definition::Policy const*)@plt>
    */
    xp2::unimplemented(0x2294d50);
}

} // namespace xp2::GameCore::Definition
