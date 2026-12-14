#include "xp2/GameCore/Definition/ProjectRequiredBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229b3f0
const char * ProjectRequiredBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b3f0: lea    rax,[rip+0xbb7633]        # 2e52a2a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ce0a>
    0x229b3f7: ret
    */
    xp2::unimplemented(0x229b3f0);
}

// XP2 pending 0x229b400
void ProjectRequiredBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Building * requiredBuildingReference) {
    /* XP2 assembly
    0x229b400: jmp    1f8e280 <GameCore::Definition::Project::SetRequiredBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x229b400);
}

} // namespace xp2::GameCore::Definition
