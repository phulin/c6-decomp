#include "xp2/GameCore/Definition/CommemorationTypeMinimumGameEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228bab0
const char * CommemorationTypeMinimumGameEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bab0: lea    rax,[rip+0xbbce5e]        # 2e48915 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12cf5>
    0x228bab7: ret
    */
    xp2::unimplemented(0x228bab0);
}

// XP2 pending 0x228bac0
void CommemorationTypeMinimumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::CommemorationType * commemorationType, const GameCore::Definition::Era * minimumGameEraReference) {
    /* XP2 assembly
    0x228bac0: jmp    1eb96f0 <GameCore::Definition::CommemorationType::SetMinimumGameEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x228bac0);
}

} // namespace xp2::GameCore::Definition
