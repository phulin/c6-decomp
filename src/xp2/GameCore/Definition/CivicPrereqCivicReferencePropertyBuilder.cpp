#include "xp2/GameCore/Definition/CivicPrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22895f0
const char * CivicPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22895f0: lea    rax,[rip+0xbbe949]        # 2e47f40 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12320>
    0x22895f7: ret
    */
    xp2::unimplemented(0x22895f0);
}

// XP2 pending 0x2289620
void CivicPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicPrereq * civicPrereq, const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x2289620: jmp    1f06e60 <GameCore::Definition::CivicPrereq::SetCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x2289620);
}

} // namespace xp2::GameCore::Definition
