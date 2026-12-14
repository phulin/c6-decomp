#include "xp2/GameCore/Definition/GreatPersonClassUnitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2295f30
const char * GreatPersonClassUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295f30: lea    rax,[rip+0xbb7d42]        # 2e4dc79 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18059>
    0x2295f37: ret
    */
    xp2::unimplemented(0x2295f30);
}

// XP2 pending 0x2295f40
void GreatPersonClassUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2295f40: jmp    1ecc3a0 <GameCore::Definition::GreatPersonClass::SetUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    xp2::unimplemented(0x2295f40);
}

} // namespace xp2::GameCore::Definition
