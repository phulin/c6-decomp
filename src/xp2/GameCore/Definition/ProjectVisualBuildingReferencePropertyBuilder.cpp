#include "xp2/GameCore/Definition/ProjectVisualBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229b420
const char * ProjectVisualBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b420: lea    rax,[rip+0xbb769c]        # 2e52ac3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cea3>
    0x229b427: ret
    */
    xp2::unimplemented(0x229b420);
}

// XP2 pending 0x229b430
void ProjectVisualBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Building * visualBuildingReference) {
    /* XP2 assembly
    0x229b430: jmp    1ef9710 <GameCore::Definition::Project::SetVisualBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x229b430);
}

} // namespace xp2::GameCore::Definition
