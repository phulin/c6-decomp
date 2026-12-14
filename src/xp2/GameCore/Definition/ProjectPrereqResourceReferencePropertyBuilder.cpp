#include "xp2/GameCore/Definition/ProjectPrereqResourceReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229b390
const char * ProjectPrereqResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b390: lea    rax,[rip+0xbb7564]        # 2e528fb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ccdb>
    0x229b397: ret
    */
    xp2::unimplemented(0x229b390);
}

// XP2 pending 0x229b3a0
void ProjectPrereqResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Resource * prereqResourceReference) {
    /* XP2 assembly
    0x229b3a0: jmp    1e80e80 <GameCore::Definition::Project::SetPrereqResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    xp2::unimplemented(0x229b3a0);
}

} // namespace xp2::GameCore::Definition
