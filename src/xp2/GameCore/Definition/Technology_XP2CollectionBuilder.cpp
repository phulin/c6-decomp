#include "xp2/GameCore/Definition/Technology_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2219bc0
const char * Technology_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2219bc0: lea    rax,[rip+0xc285dc]        # 2e421a3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc583>
    0x2219bc7: ret
    */
    xp2::unimplemented(0x2219bc0);
}

// XP2 pending 0x2219bd0
const char * Technology_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2219bd0: lea    rax,[rip+0xc285f2]        # 2e421c9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc5a9>
    0x2219bd7: ret
    */
    xp2::unimplemented(0x2219bd0);
}

} // namespace xp2::GameCore::Definition
