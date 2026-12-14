#include "xp2/GameCore/Definition/TechnologyCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22198c0
const char * TechnologyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22198c0: lea    rax,[rip+0xc28718]        # 2e41fdf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc3bf>
    0x22198c7: ret
    */
    xp2::unimplemented(0x22198c0);
}

// XP2 pending 0x22198d0
const char * TechnologyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22198d0: lea    rax,[rip+0xc2872a]        # 2e42001 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc3e1>
    0x22198d7: ret
    */
    xp2::unimplemented(0x22198d0);
}

} // namespace xp2::GameCore::Definition
