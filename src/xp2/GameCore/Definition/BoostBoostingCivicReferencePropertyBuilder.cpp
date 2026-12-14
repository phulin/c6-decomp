#include "xp2/GameCore/Definition/BoostBoostingCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284230
const char * BoostBoostingCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284230: lea    rax,[rip+0xbc11fa]        # 2e45431 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf811>
    0x2284237: ret
    */
    xp2::unimplemented(0x2284230);
}

// XP2 pending 0x2284270
void BoostBoostingCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Civic * boostingCivicReference) {
    /* XP2 assembly
    0x2284270: jmp    1e98de0 <GameCore::Definition::Boost::SetBoostingCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x2284270);
}

} // namespace xp2::GameCore::Definition
