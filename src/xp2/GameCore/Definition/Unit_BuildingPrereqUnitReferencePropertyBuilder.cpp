#include "xp2/GameCore/Definition/Unit_BuildingPrereqUnitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23257a0
const char * Unit_BuildingPrereqUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23257a0: lea    rax,[rip+0xb33581]        # 2e58d28 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x23108>
    0x23257a7: ret
    */
    xp2::unimplemented(0x23257a0);
}

// XP2 pending 0x23257b0
void Unit_BuildingPrereqUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_BuildingPrereq * unit_BuildingPrereq, const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x23257b0: jmp    1e3d8d0 <GameCore::Definition::Unit_BuildingPrereq::SetUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    xp2::unimplemented(0x23257b0);
}

} // namespace xp2::GameCore::Definition
