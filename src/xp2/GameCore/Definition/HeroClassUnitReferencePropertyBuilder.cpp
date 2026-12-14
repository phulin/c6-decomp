#include "xp2/GameCore/Definition/HeroClassUnitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2296aa0
const char * HeroClassUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296aa0: lea    rax,[rip+0xbb80cd]        # 2e4eb74 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18f54>
    0x2296aa7: ret
    */
    xp2::unimplemented(0x2296aa0);
}

// XP2 pending 0x2296ab0
void HeroClassUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClass * heroClass, const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2296ab0: jmp    1ed5e20 <GameCore::Definition::HeroClass::SetUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    xp2::unimplemented(0x2296ab0);
}

} // namespace xp2::GameCore::Definition
