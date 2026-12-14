#include "xp2/GameCore/Definition/ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229a6f0
const char * ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a6f0: lea    rax,[rip+0xbb7add]        # 2e521d4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c5b4>
    0x229a6f7: ret
    */
    xp2::unimplemented(0x229a6f0);
}

// XP2 pending 0x229a700
void ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference) {
    /* XP2 assembly
    0x229a700: jmp    1e2f750 <GameCore::Definition::ObsoletePolicy::SetRequiresAvailableGreatPersonClassReference(GameCore::Definition::GreatPersonClass const*)@plt>
    */
    xp2::unimplemented(0x229a700);
}

} // namespace xp2::GameCore::Definition
