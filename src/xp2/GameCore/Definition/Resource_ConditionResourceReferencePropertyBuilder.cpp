#include "xp2/GameCore/Definition/Resource_ConditionResourceReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2320470
const char * Resource_ConditionResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320470: lea    rax,[rip+0xb34472]        # 2e548e9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ecc9>
    0x2320477: ret
    */
    xp2::unimplemented(0x2320470);
}

// XP2 pending 0x2320490
void Resource_ConditionResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Condition * resource_Condition, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2320490: jmp    1eeefe0 <GameCore::Definition::Resource_Condition::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    xp2::unimplemented(0x2320490);
}

} // namespace xp2::GameCore::Definition
