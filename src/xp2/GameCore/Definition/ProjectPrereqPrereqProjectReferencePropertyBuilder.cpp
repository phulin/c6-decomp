#include "xp2/GameCore/Definition/ProjectPrereqPrereqProjectReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229b7d0
const char * ProjectPrereqPrereqProjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b7d0: lea    rax,[rip+0xbb7421]        # 2e52bf8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cfd8>
    0x229b7d7: ret
    */
    xp2::unimplemented(0x229b7d0);
}

// XP2 pending 0x229b800
void ProjectPrereqPrereqProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::ProjectPrereq * projectPrereq, const GameCore::Definition::Project * prereqProjectReference) {
    /* XP2 assembly
    0x229b800: jmp    1e08050 <GameCore::Definition::ProjectPrereq::SetPrereqProjectReference(GameCore::Definition::Project const*)@plt>
    */
    xp2::unimplemented(0x229b800);
}

} // namespace xp2::GameCore::Definition
