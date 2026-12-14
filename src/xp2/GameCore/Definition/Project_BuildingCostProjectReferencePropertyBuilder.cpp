#include "xp2/GameCore/Definition/Project_BuildingCostProjectReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229b8b0
const char * Project_BuildingCostProjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b8b0: lea    rax,[rip+0xbb7521]        # 2e52dd8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d1b8>
    0x229b8b7: ret
    */
    xp2::unimplemented(0x229b8b0);
}

// XP2 pending 0x229b8c0
void Project_BuildingCostProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_BuildingCost * project_BuildingCost, const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b8c0: jmp    1e7e980 <GameCore::Definition::Project_BuildingCost::SetProjectReference(GameCore::Definition::Project const*)@plt>
    */
    xp2::unimplemented(0x229b8c0);
}

} // namespace xp2::GameCore::Definition
