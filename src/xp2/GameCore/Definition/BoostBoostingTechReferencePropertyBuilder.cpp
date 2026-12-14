#include "xp2/GameCore/Definition/BoostBoostingTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284290
const char * BoostBoostingTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284290: lea    rax,[rip+0xbc122c]        # 2e454c3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf8a3>
    0x2284297: ret
    */
    xp2::unimplemented(0x2284290);
}

// XP2 pending 0x22842a0
void BoostBoostingTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Technology * boostingTechReference) {
    /* XP2 assembly
    0x22842a0: jmp    1ea1000 <GameCore::Definition::Boost::SetBoostingTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x22842a0);
}

} // namespace xp2::GameCore::Definition
