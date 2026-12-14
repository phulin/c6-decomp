#include "xp2/GameCore/Definition/BoostUnit2ReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284530
const char * BoostUnit2ReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284530: lea    rax,[rip+0xbc1553]        # 2e45a8a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfe6a>
    0x2284537: ret
    */
    xp2::unimplemented(0x2284530);
}

// XP2 pending 0x2284540
void BoostUnit2ReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Unit * unit2Reference) {
    /* XP2 assembly
    0x2284540: jmp    1f291a0 <GameCore::Definition::Boost::SetUnit2Reference(GameCore::Definition::Unit const*)@plt>
    */
    xp2::unimplemented(0x2284540);
}

} // namespace xp2::GameCore::Definition
