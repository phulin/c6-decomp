#include "xp2/GameCore/Definition/Feature_YieldChangeYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2293a00
const char * Feature_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2293a00: lea    rax,[rip+0xbb91ac]        # 2e4cbb3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16f93>
    0x2293a07: ret
    */
    xp2::unimplemented(0x2293a00);
}

// XP2 pending 0x2293a30
void Feature_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_YieldChange * feature_YieldChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2293a30: jmp    1fada40 <GameCore::Definition::Feature_YieldChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x2293a30);
}

} // namespace xp2::GameCore::Definition
