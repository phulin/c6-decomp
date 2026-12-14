#include "xp2/GameCore/Definition/GreatPersonClassPseudoYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2295f00
const char * GreatPersonClassPseudoYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295f00: lea    rax,[rip+0xbb7cca]        # 2e4dbd1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17fb1>
    0x2295f07: ret
    */
    xp2::unimplemented(0x2295f00);
}

// XP2 pending 0x2295f10
void GreatPersonClassPseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::PseudoYield * pseudoYieldReference) {
    /* XP2 assembly
    0x2295f10: jmp    1eac300 <GameCore::Definition::GreatPersonClass::SetPseudoYieldReference(GameCore::Definition::PseudoYield const*)@plt>
    */
    xp2::unimplemented(0x2295f10);
}

} // namespace xp2::GameCore::Definition
