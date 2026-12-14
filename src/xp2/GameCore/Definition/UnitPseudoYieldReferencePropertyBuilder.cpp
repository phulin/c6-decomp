#include "xp2/GameCore/Definition/UnitPseudoYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23244f0
const char * UnitPseudoYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23244f0: lea    rax,[rip+0xb338b1]        # 2e57da8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22188>
    0x23244f7: ret
    */
    xp2::unimplemented(0x23244f0);
}

// XP2 pending 0x2324500
void UnitPseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::PseudoYield * pseudoYieldReference) {
    /* XP2 assembly
    0x2324500: jmp    1e99ac0 <GameCore::Definition::Unit::SetPseudoYieldReference(GameCore::Definition::PseudoYield const*)@plt>
    */
    xp2::unimplemented(0x2324500);
}

} // namespace xp2::GameCore::Definition
