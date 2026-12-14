#include "xp2/GameCore/Definition/MomentMinimumGameEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2299d90
const char * MomentMinimumGameEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299d90: lea    rax,[rip+0xbb7404]        # 2e5119b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b57b>
    0x2299d97: ret
    */
    xp2::unimplemented(0x2299d90);
}

// XP2 pending 0x2299da0
void MomentMinimumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * minimumGameEraReference) {
    /* XP2 assembly
    0x2299da0: jmp    1ef9fc0 <GameCore::Definition::Moment::SetMinimumGameEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x2299da0);
}

} // namespace xp2::GameCore::Definition
