#include "xp2/GameCore/Definition/UnitOperationTargetDistrictReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324eb0
const char * UnitOperationTargetDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324eb0: lea    rax,[rip+0xb336fa]        # 2e585b1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22991>
    0x2324eb7: ret
    */
    xp2::unimplemented(0x2324eb0);
}

// XP2 pending 0x2324ec0
void UnitOperationTargetDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::District * targetDistrictReference) {
    /* XP2 assembly
    0x2324ec0: jmp    1f5c500 <GameCore::Definition::UnitOperation::SetTargetDistrictReference(GameCore::Definition::District const*)@plt>
    */
    xp2::unimplemented(0x2324ec0);
}

} // namespace xp2::GameCore::Definition
