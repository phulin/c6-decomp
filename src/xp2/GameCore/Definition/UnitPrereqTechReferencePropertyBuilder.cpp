#include "xp2/GameCore/Definition/UnitPrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324490
const char * UnitPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324490: lea    rax,[rip+0xb337d7]        # 2e57c6e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2204e>
    0x2324497: ret
    */
    xp2::unimplemented(0x2324490);
}

// XP2 pending 0x23244a0
void UnitPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x23244a0: jmp    1ef91b0 <GameCore::Definition::Unit::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x23244a0);
}

} // namespace xp2::GameCore::Definition
