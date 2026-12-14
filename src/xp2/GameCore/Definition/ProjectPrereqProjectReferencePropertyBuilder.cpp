#include "xp2/GameCore/Definition/ProjectPrereqProjectReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229b820
const char * ProjectPrereqProjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b820: lea    rax,[rip+0xbb746f]        # 2e52c96 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d076>
    0x229b827: ret
    */
    xp2::unimplemented(0x229b820);
}

// XP2 pending 0x229b830
void ProjectPrereqProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::ProjectPrereq * projectPrereq, const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b830: jmp    1f0a470 <GameCore::Definition::ProjectPrereq::SetProjectReference(GameCore::Definition::Project const*)@plt>
    */
    xp2::unimplemented(0x229b830);
}

} // namespace xp2::GameCore::Definition
