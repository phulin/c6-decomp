#include "xp2/GameCore/Definition/Project_XP2CreateBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229bd90
const char * Project_XP2CreateBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229bd90: lea    rax,[rip+0xbb741e]        # 2e531b5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d595>
    0x229bd97: ret
    */
    xp2::unimplemented(0x229bd90);
}

// XP2 pending 0x229bda0
void Project_XP2CreateBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, const GameCore::Definition::Building * createBuildingReference) {
    /* XP2 assembly
    0x229bda0: jmp    1e8a360 <GameCore::Definition::Project_XP2::SetCreateBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x229bda0);
}

} // namespace xp2::GameCore::Definition
