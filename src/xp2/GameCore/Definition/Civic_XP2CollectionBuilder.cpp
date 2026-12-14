#include "xp2/GameCore/Definition/Civic_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ef910
const char * Civic_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ef910: lea    rax,[rip+0xc486f6]        # 2e3800d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x23ed>
    0x21ef917: ret
    */
    xp2::unimplemented(0x21ef910);
}

// XP2 pending 0x21ef920
const char * Civic_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ef920: lea    rax,[rip+0xc48706]        # 2e3802d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x240d>
    0x21ef927: ret
    */
    xp2::unimplemented(0x21ef920);
}

} // namespace xp2::GameCore::Definition
