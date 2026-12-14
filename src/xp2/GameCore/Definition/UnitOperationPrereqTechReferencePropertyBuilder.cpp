#include "xp2/GameCore/Definition/UnitOperationPrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324e80
const char * UnitOperationPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324e80: lea    rax,[rip+0xb3368c]        # 2e58513 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x228f3>
    0x2324e87: ret
    */
    xp2::unimplemented(0x2324e80);
}

// XP2 pending 0x2324e90
void UnitOperationPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2324e90: jmp    1e407e0 <GameCore::Definition::UnitOperation::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x2324e90);
}

} // namespace xp2::GameCore::Definition
