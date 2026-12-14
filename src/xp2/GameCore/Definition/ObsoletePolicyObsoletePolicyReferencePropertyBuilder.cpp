#include "xp2/GameCore/Definition/ObsoletePolicyObsoletePolicyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229a660
const char * ObsoletePolicyObsoletePolicyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a660: lea    rax,[rip+0xbb7a39]        # 2e520a0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c480>
    0x229a667: ret
    */
    xp2::unimplemented(0x229a660);
}

// XP2 pending 0x229a6a0
void ObsoletePolicyObsoletePolicyReferencePropertyBuilder::AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::Policy * obsoletePolicyReference) {
    /* XP2 assembly
    0x229a6a0: jmp    1f70bf0 <GameCore::Definition::ObsoletePolicy::SetObsoletePolicyReference(GameCore::Definition::Policy const*)@plt>
    */
    xp2::unimplemented(0x229a6a0);
}

} // namespace xp2::GameCore::Definition
