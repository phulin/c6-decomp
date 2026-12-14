#include "xp2/GameCore/Definition/GovernmentPrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2294d70
const char * GovernmentPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294d70: lea    rax,[rip+0xbb83bc]        # 2e4d133 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17513>
    0x2294d77: ret
    */
    xp2::unimplemented(0x2294d70);
}

// XP2 pending 0x2294d80
void GovernmentPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government * government, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2294d80: jmp    1f662d0 <GameCore::Definition::Government::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x2294d80);
}

} // namespace xp2::GameCore::Definition
