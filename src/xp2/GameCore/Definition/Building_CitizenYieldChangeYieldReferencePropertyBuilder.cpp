#include "xp2/GameCore/Definition/Building_CitizenYieldChangeYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2287580
const char * Building_CitizenYieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287580: lea    rax,[rip+0xbbf9a3]        # 2e46f2a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1130a>
    0x2287587: ret
    */
    xp2::unimplemented(0x2287580);
}

// XP2 pending 0x22875b0
void Building_CitizenYieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_CitizenYieldChange * building_CitizenYieldChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x22875b0: jmp    1f118c0 <GameCore::Definition::Building_CitizenYieldChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x22875b0);
}

} // namespace xp2::GameCore::Definition
