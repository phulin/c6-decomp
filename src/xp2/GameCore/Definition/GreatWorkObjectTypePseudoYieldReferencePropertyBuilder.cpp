#include "xp2/GameCore/Definition/GreatWorkObjectTypePseudoYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22968d0
const char * GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22968d0: lea    rax,[rip+0xbb7f50]        # 2e4e827 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18c07>
    0x22968d7: ret
    */
    xp2::unimplemented(0x22968d0);
}

// XP2 pending 0x22968e0
void GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWorkObjectType * greatWorkObjectType, const GameCore::Definition::PseudoYield * pseudoYieldReference) {
    /* XP2 assembly
    0x22968e0: jmp    1e8eee0 <GameCore::Definition::GreatWorkObjectType::SetPseudoYieldReference(GameCore::Definition::PseudoYield const*)@plt>
    */
    xp2::unimplemented(0x22968e0);
}

} // namespace xp2::GameCore::Definition
