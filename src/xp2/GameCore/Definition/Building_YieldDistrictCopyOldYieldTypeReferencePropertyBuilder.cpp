#include "xp2/GameCore/Definition/Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2287d00
const char * Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287d00: lea    rax,[rip+0xbbfb42]        # 2e47849 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11c29>
    0x2287d07: ret
    */
    xp2::unimplemented(0x2287d00);
}

// XP2 pending 0x2287d10
void Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Yield * oldYieldTypeReference) {
    /* XP2 assembly
    0x2287d10: jmp    1fad1d0 <GameCore::Definition::Building_YieldDistrictCopy::SetOldYieldTypeReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x2287d10);
}

} // namespace xp2::GameCore::Definition
