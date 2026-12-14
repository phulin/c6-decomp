#include "xp2/GameCore/Definition/ImprovementYieldFromAppealReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22989b0
const char * ImprovementYieldFromAppealReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22989b0: lea    rax,[rip+0xbb6dba]        # 2e4f771 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19b51>
    0x22989b7: ret
    */
    xp2::unimplemented(0x22989b0);
}

// XP2 pending 0x22989c0
void ImprovementYieldFromAppealReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Yield * yieldFromAppealReference) {
    /* XP2 assembly
    0x22989c0: jmp    1e87480 <GameCore::Definition::Improvement::SetYieldFromAppealReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x22989c0);
}

} // namespace xp2::GameCore::Definition
