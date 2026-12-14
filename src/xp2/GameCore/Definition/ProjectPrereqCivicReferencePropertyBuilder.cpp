#include "xp2/GameCore/Definition/ProjectPrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229b300
const char * ProjectPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b300: lea    rax,[rip+0xbb743f]        # 2e52746 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cb26>
    0x229b307: ret
    */
    xp2::unimplemented(0x229b300);
}

// XP2 pending 0x229b310
void ProjectPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x229b310: jmp    1ee4660 <GameCore::Definition::Project::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x229b310);
}

} // namespace xp2::GameCore::Definition
