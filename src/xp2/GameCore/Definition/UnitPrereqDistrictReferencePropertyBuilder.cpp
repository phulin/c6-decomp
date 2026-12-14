#include "xp2/GameCore/Definition/UnitPrereqDistrictReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324460
const char * UnitPrereqDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324460: lea    rax,[rip+0xb33773]        # 2e57bda <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21fba>
    0x2324467: ret
    */
    xp2::unimplemented(0x2324460);
}

// XP2 pending 0x2324470
void UnitPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::District * prereqDistrictReference) {
    /* XP2 assembly
    0x2324470: jmp    1fb30f0 <GameCore::Definition::Unit::SetPrereqDistrictReference(GameCore::Definition::District const*)@plt>
    */
    xp2::unimplemented(0x2324470);
}

} // namespace xp2::GameCore::Definition
