#include "xp2/GameCore/Definition/PolicyPrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229aac0
const char * PolicyPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229aac0: lea    rax,[rip+0xbb785f]        # 2e52326 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c706>
    0x229aac7: ret
    */
    xp2::unimplemented(0x229aac0);
}

// XP2 pending 0x229aad0
void PolicyPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x229aad0: jmp    1fab9b0 <GameCore::Definition::Policy::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x229aad0);
}

} // namespace xp2::GameCore::Definition
