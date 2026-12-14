#include "xp2/GameCore/Definition/Building_YieldChangeYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2287bd0
const char * Building_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287bd0: lea    rax,[rip+0xbbf9e6]        # 2e475bd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1199d>
    0x2287bd7: ret
    */
    xp2::unimplemented(0x2287bd0);
}

// XP2 pending 0x2287c00
void Building_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldChange * building_YieldChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2287c00: jmp    1f841f0 <GameCore::Definition::Building_YieldChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x2287c00);
}

} // namespace xp2::GameCore::Definition
