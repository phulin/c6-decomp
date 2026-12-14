#include "xp2/GameCore/Definition/Resource_ConsumptionResourceReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23204b0
const char * Resource_ConsumptionResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23204b0: lea    rax,[rip+0xb344d2]        # 2e54989 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ed69>
    0x23204b7: ret
    */
    xp2::unimplemented(0x23204b0);
}

// XP2 pending 0x23204d0
void Resource_ConsumptionResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x23204d0: jmp    1f2f6f0 <GameCore::Definition::Resource_Consumption::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    xp2::unimplemented(0x23204d0);
}

} // namespace xp2::GameCore::Definition
