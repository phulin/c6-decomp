#include "xp2/GameCore/Definition/FeatureRemoveTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22931a0
const char * FeatureRemoveTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22931a0: lea    rax,[rip+0xbb951a]        # 2e4c6c1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16aa1>
    0x22931a7: ret
    */
    xp2::unimplemented(0x22931a0);
}

// XP2 pending 0x22931b0
void FeatureRemoveTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature * feature, const GameCore::Definition::Technology * removeTechReference) {
    /* XP2 assembly
    0x22931b0: jmp    1f8c870 <GameCore::Definition::Feature::SetRemoveTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x22931b0);
}

} // namespace xp2::GameCore::Definition
