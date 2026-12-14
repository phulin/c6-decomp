#include "xp2/GameCore/Definition/Feature_AdjacentYieldYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2293930
const char * Feature_AdjacentYieldYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2293930: lea    rax,[rip+0xbb90b6]        # 2e4c9ed <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16dcd>
    0x2293937: ret
    */
    xp2::unimplemented(0x2293930);
}

// XP2 pending 0x2293960
void Feature_AdjacentYieldYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_AdjacentYield * feature_AdjacentYield, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2293960: jmp    1e78530 <GameCore::Definition::Feature_AdjacentYield::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x2293960);
}

} // namespace xp2::GameCore::Definition
