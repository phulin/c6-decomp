#include "xp2/GameCore/Definition/GreatWorkGreatWorkObjectReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22964d0
const char * GreatWorkGreatWorkObjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22964d0: lea    rax,[rip+0xbb8066]        # 2e4e53d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1891d>
    0x22964d7: ret
    */
    xp2::unimplemented(0x22964d0);
}

// XP2 pending 0x22964e0
void GreatWorkGreatWorkObjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::GreatWorkObjectType * greatWorkObjectReference) {
    /* XP2 assembly
    0x22964e0: jmp    1e415e0 <GameCore::Definition::GreatWork::SetGreatWorkObjectReference(GameCore::Definition::GreatWorkObjectType const*)@plt>
    */
    xp2::unimplemented(0x22964e0);
}

} // namespace xp2::GameCore::Definition
