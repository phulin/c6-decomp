#include "xp2/GameCore/Definition/BoostUnit1ReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284500
const char * BoostUnit1ReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284500: lea    rax,[rip+0xbc14fb]        # 2e45a02 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfde2>
    0x2284507: ret
    */
    xp2::unimplemented(0x2284500);
}

// XP2 pending 0x2284510
void BoostUnit1ReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Unit * unit1Reference) {
    /* XP2 assembly
    0x2284510: jmp    1eb7690 <GameCore::Definition::Boost::SetUnit1Reference(GameCore::Definition::Unit const*)@plt>
    */
    xp2::unimplemented(0x2284510);
}

} // namespace xp2::GameCore::Definition
