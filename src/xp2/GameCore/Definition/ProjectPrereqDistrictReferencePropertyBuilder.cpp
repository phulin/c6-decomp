#include "xp2/GameCore/Definition/ProjectPrereqDistrictReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229b330
const char * ProjectPrereqDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b330: lea    rax,[rip+0xbb749d]        # 2e527d4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cbb4>
    0x229b337: ret
    */
    xp2::unimplemented(0x229b330);
}

// XP2 pending 0x229b340
void ProjectPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::District * prereqDistrictReference) {
    /* XP2 assembly
    0x229b340: jmp    1edf540 <GameCore::Definition::Project::SetPrereqDistrictReference(GameCore::Definition::District const*)@plt>
    */
    xp2::unimplemented(0x229b340);
}

} // namespace xp2::GameCore::Definition
