#include "xp2/GameCore/Definition/BoostBoostReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22842c0
const char * BoostBoostReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22842c0: lea    rax,[rip+0xbc1298]        # 2e4555f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf93f>
    0x22842c7: ret
    */
    xp2::unimplemented(0x22842c0);
}

// XP2 pending 0x2284320
void BoostBoostReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::BoostName * boostReference) {
    /* XP2 assembly
    0x2284320: jmp    1eb3370 <GameCore::Definition::Boost::SetBoostReference(GameCore::Definition::BoostName const*)@plt>
    */
    xp2::unimplemented(0x2284320);
}

} // namespace xp2::GameCore::Definition
