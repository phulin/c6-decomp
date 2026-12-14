#include "xp2/GameCore/Definition/CivicCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ef520
const char * CivicCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ef520: lea    rax,[rip+0xc4895a]        # 2e37e81 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2261>
    0x21ef527: ret
    */
    xp2::unimplemented(0x21ef520);
}

// XP2 pending 0x21ef530
const char * CivicCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ef530: lea    rax,[rip+0xc48966]        # 2e37e9d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x227d>
    0x21ef537: ret
    */
    xp2::unimplemented(0x21ef530);
}

} // namespace xp2::GameCore::Definition
