#include "xp2/GameCore/Definition/Project_YieldConversionProjectReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229be20
const char * Project_YieldConversionProjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229be20: lea    rax,[rip+0xbb7561]        # 2e53388 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d768>
    0x229be27: ret
    */
    xp2::unimplemented(0x229be20);
}

// XP2 pending 0x229be50
void Project_YieldConversionProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_YieldConversion * project_YieldConversion, const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229be50: jmp    1e438a0 <GameCore::Definition::Project_YieldConversion::SetProjectReference(GameCore::Definition::Project const*)@plt>
    */
    xp2::unimplemented(0x229be50);
}

} // namespace xp2::GameCore::Definition
