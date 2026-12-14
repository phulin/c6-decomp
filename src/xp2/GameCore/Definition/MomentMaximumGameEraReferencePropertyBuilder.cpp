#include "xp2/GameCore/Definition/MomentMaximumGameEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2299d60
const char * MomentMaximumGameEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299d60: lea    rax,[rip+0xbb73a8]        # 2e5110f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b4ef>
    0x2299d67: ret
    */
    xp2::unimplemented(0x2299d60);
}

// XP2 pending 0x2299d70
void MomentMaximumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * maximumGameEraReference) {
    /* XP2 assembly
    0x2299d70: jmp    1e311c0 <GameCore::Definition::Moment::SetMaximumGameEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x2299d70);
}

} // namespace xp2::GameCore::Definition
