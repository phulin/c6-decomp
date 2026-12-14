#include "xp2/GameCore/Definition/MomentCommemorationReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2299d00
const char * MomentCommemorationReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299d00: lea    rax,[rip+0xbb7361]        # 2e51068 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b448>
    0x2299d07: ret
    */
    xp2::unimplemented(0x2299d00);
}

// XP2 pending 0x2299d40
void MomentCommemorationReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::CommemorationType * commemorationReference) {
    /* XP2 assembly
    0x2299d40: jmp    1eb2cb0 <GameCore::Definition::Moment::SetCommemorationReference(GameCore::Definition::CommemorationType const*)@plt>
    */
    xp2::unimplemented(0x2299d40);
}

} // namespace xp2::GameCore::Definition
