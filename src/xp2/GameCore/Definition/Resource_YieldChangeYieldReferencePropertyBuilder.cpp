#include "xp2/GameCore/Definition/Resource_YieldChangeYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23205b0
const char * Resource_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23205b0: lea    rax,[rip+0xb346ec]        # 2e54ca3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f083>
    0x23205b7: ret
    */
    xp2::unimplemented(0x23205b0);
}

// XP2 pending 0x23205c0
void Resource_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_YieldChange * resource_YieldChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x23205c0: jmp    1f3e800 <GameCore::Definition::Resource_YieldChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x23205c0);
}

} // namespace xp2::GameCore::Definition
