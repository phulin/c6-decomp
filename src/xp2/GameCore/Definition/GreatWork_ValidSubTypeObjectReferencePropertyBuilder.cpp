#include "xp2/GameCore/Definition/GreatWork_ValidSubTypeObjectReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2296900
const char * GreatWork_ValidSubTypeObjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296900: lea    rax,[rip+0xbb7fca]        # 2e4e8d1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18cb1>
    0x2296907: ret
    */
    xp2::unimplemented(0x2296900);
}

// XP2 pending 0x2296940
void GreatWork_ValidSubTypeObjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork_ValidSubType * greatWork_ValidSubType, const GameCore::Definition::GreatWorkObjectType * objectReference) {
    /* XP2 assembly
    0x2296940: jmp    1eb9f80 <GameCore::Definition::GreatWork_ValidSubType::SetObjectReference(GameCore::Definition::GreatWorkObjectType const*)@plt>
    */
    xp2::unimplemented(0x2296940);
}

} // namespace xp2::GameCore::Definition
