#include "xp2/GameCore/Definition/GreatPersonClassDistrictReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2295b40
const char * GreatPersonClassDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295b40: lea    rax,[rip+0xbb7f33]        # 2e4da7a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17e5a>
    0x2295b47: ret
    */
    xp2::unimplemented(0x2295b40);
}

// XP2 pending 0x2295b70
void GreatPersonClassDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x2295b70: jmp    1e4f7a0 <GameCore::Definition::GreatPersonClass::SetDistrictReference(GameCore::Definition::District const*)@plt>
    */
    xp2::unimplemented(0x2295b70);
}

} // namespace xp2::GameCore::Definition
