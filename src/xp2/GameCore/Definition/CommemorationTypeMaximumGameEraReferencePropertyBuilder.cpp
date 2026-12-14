#include "xp2/GameCore/Definition/CommemorationTypeMaximumGameEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228ba80
const char * CommemorationTypeMaximumGameEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228ba80: lea    rax,[rip+0xbbcdf7]        # 2e4887e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12c5e>
    0x228ba87: ret
    */
    xp2::unimplemented(0x228ba80);
}

// XP2 pending 0x228ba90
void CommemorationTypeMaximumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::CommemorationType * commemorationType, const GameCore::Definition::Era * maximumGameEraReference) {
    /* XP2 assembly
    0x228ba90: jmp    1e9fec0 <GameCore::Definition::CommemorationType::SetMaximumGameEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x228ba90);
}

} // namespace xp2::GameCore::Definition
