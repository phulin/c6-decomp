#include "xp2/GameCore/Definition/DistrictPrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228ee20
const char * DistrictPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228ee20: lea    rax,[rip+0xbbb8a3]        # 2e4a6ca <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14aaa>
    0x228ee27: ret
    */
    xp2::unimplemented(0x228ee20);
}

// XP2 pending 0x228ee30
void DistrictPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x228ee30: jmp    1e234b0 <GameCore::Definition::District::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x228ee30);
}

} // namespace xp2::GameCore::Definition
