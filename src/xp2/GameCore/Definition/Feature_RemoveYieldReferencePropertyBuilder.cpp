#include "xp2/GameCore/Definition/Feature_RemoveYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22939d0
const char * Feature_RemoveYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22939d0: lea    rax,[rip+0xbb9149]        # 2e4cb20 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16f00>
    0x22939d7: ret
    */
    xp2::unimplemented(0x22939d0);
}

// XP2 pending 0x22939e0
void Feature_RemoveYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_Remove * feature_Remove, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x22939e0: jmp    1f650a0 <GameCore::Definition::Feature_Remove::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x22939e0);
}

} // namespace xp2::GameCore::Definition
