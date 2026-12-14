#include "xp2/GameCore/Definition/Project_XP2RequiredBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229bdf0
const char * Project_XP2RequiredBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229bdf0: lea    rax,[rip+0xbb74f4]        # 2e532eb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d6cb>
    0x229bdf7: ret
    */
    xp2::unimplemented(0x229bdf0);
}

// XP2 pending 0x229be00
void Project_XP2RequiredBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, const GameCore::Definition::Building * requiredBuildingReference) {
    /* XP2 assembly
    0x229be00: jmp    1ea4750 <GameCore::Definition::Project_XP2::SetRequiredBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x229be00);
}

} // namespace xp2::GameCore::Definition
