#include "xp2/GameCore/Definition/TechnologyPrereqCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22199c0
const char * TechnologyPrereqCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22199c0: lea    rax,[rip+0xc286f2]        # 2e420b9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc499>
    0x22199c7: ret
    */
    xp2::unimplemented(0x22199c0);
}

// XP2 pending 0x22199d0
const char * TechnologyPrereqCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22199d0: lea    rax,[rip+0xc28709]        # 2e420e0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc4c0>
    0x22199d7: ret
    */
    xp2::unimplemented(0x22199d0);
}

} // namespace xp2::GameCore::Definition
