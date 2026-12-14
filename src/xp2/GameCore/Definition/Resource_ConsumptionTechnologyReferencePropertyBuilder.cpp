#include "xp2/GameCore/Definition/Resource_ConsumptionTechnologyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23204f0
const char * Resource_ConsumptionTechnologyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23204f0: lea    rax,[rip+0xb34533]        # 2e54a2a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ee0a>
    0x23204f7: ret
    */
    xp2::unimplemented(0x23204f0);
}

// XP2 pending 0x2320500
void Resource_ConsumptionTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Technology * technologyReference) {
    /* XP2 assembly
    0x2320500: jmp    1e1e780 <GameCore::Definition::Resource_Consumption::SetTechnologyReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x2320500);
}

} // namespace xp2::GameCore::Definition
