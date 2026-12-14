#include "xp2/GameCore/Definition/CivicPrereqPrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2289640
const char * CivicPrereqPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2289640: lea    rax,[rip+0xbbe985]        # 2e47fcc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x123ac>
    0x2289647: ret
    */
    xp2::unimplemented(0x2289640);
}

// XP2 pending 0x2289650
void CivicPrereqPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicPrereq * civicPrereq, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2289650: jmp    1e41cc0 <GameCore::Definition::CivicPrereq::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x2289650);
}

} // namespace xp2::GameCore::Definition
