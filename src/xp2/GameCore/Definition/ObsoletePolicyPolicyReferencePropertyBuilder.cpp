#include "xp2/GameCore/Definition/ObsoletePolicyPolicyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229a6c0
const char * ObsoletePolicyPolicyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a6c0: lea    rax,[rip+0xbb7a75]        # 2e5213c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c51c>
    0x229a6c7: ret
    */
    xp2::unimplemented(0x229a6c0);
}

// XP2 pending 0x229a6d0
void ObsoletePolicyPolicyReferencePropertyBuilder::AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::Policy * policyReference) {
    /* XP2 assembly
    0x229a6d0: jmp    1ed0690 <GameCore::Definition::ObsoletePolicy::SetPolicyReference(GameCore::Definition::Policy const*)@plt>
    */
    xp2::unimplemented(0x229a6d0);
}

} // namespace xp2::GameCore::Definition
