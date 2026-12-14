#include "xp2/GameCore/Definition/ProjectPrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229b3c0
const char * ProjectPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b3c0: lea    rax,[rip+0xbb75cb]        # 2e52992 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cd72>
    0x229b3c7: ret
    */
    xp2::unimplemented(0x229b3c0);
}

// XP2 pending 0x229b3d0
void ProjectPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x229b3d0: jmp    1f8e430 <GameCore::Definition::Project::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x229b3d0);
}

} // namespace xp2::GameCore::Definition
