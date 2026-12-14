#include "xp2/GameCore/Definition/Project_ResourceCostProjectReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229b960
const char * Project_ResourceCostProjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b960: lea    rax,[rip+0xbb7672]        # 2e52fd9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d3b9>
    0x229b967: ret
    */
    xp2::unimplemented(0x229b960);
}

// XP2 pending 0x229b9a0
void Project_ResourceCostProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_ResourceCost * project_ResourceCost, const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b9a0: jmp    1f0de80 <GameCore::Definition::Project_ResourceCost::SetProjectReference(GameCore::Definition::Project const*)@plt>
    */
    xp2::unimplemented(0x229b9a0);
}

} // namespace xp2::GameCore::Definition
