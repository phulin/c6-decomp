#include "xp2/GameCore/Definition/BuildingAdjacentDistrictReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22845b0
const char * BuildingAdjacentDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22845b0: lea    rax,[rip+0xbc15f4]        # 2e45bab <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xff8b>
    0x22845b7: ret
    */
    xp2::unimplemented(0x22845b0);
}

// XP2 pending 0x22845e0
void BuildingAdjacentDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::District * adjacentDistrictReference) {
    /* XP2 assembly
    0x22845e0: jmp    1e3a410 <GameCore::Definition::Building::SetAdjacentDistrictReference(GameCore::Definition::District const*)@plt>
    */
    xp2::unimplemented(0x22845e0);
}

} // namespace xp2::GameCore::Definition
