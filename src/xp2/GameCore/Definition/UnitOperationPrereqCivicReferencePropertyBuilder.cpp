#include "xp2/GameCore/Definition/UnitOperationPrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324e40
const char * UnitOperationPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324e40: lea    rax,[rip+0xb33638]        # 2e5847f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2285f>
    0x2324e47: ret
    */
    xp2::unimplemented(0x2324e40);
}

// XP2 pending 0x2324e60
void UnitOperationPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2324e60: jmp    1e41740 <GameCore::Definition::UnitOperation::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x2324e60);
}

} // namespace xp2::GameCore::Definition
