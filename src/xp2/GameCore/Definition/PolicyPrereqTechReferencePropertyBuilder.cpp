#include "xp2/GameCore/Definition/PolicyPrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229aaf0
const char * PolicyPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229aaf0: lea    rax,[rip+0xbb78bd]        # 2e523b4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c794>
    0x229aaf7: ret
    */
    xp2::unimplemented(0x229aaf0);
}

// XP2 pending 0x229ab00
void PolicyPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x229ab00: jmp    1fb28c0 <GameCore::Definition::Policy::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x229ab00);
}

} // namespace xp2::GameCore::Definition
