#include "xp2/GameCore/Definition/UnitYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324960
const char * UnitYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324960: lea    rax,[rip+0xb33798]        # 2e580ff <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x224df>
    0x2324967: ret
    */
    xp2::unimplemented(0x2324960);
}

// XP2 pending 0x2324970
void UnitYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2324970: jmp    1f4ebc0 <GameCore::Definition::Unit::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x2324970);
}

} // namespace xp2::GameCore::Definition
