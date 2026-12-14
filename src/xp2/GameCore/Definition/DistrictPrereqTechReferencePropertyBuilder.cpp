#include "xp2/GameCore/Definition/DistrictPrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228ee50
const char * DistrictPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228ee50: lea    rax,[rip+0xbbb902]        # 2e4a759 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14b39>
    0x228ee57: ret
    */
    xp2::unimplemented(0x228ee50);
}

// XP2 pending 0x228ee60
void DistrictPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x228ee60: jmp    1ef0b60 <GameCore::Definition::District::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x228ee60);
}

} // namespace xp2::GameCore::Definition
