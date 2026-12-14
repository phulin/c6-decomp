#include "xp2/GameCore/Definition/Project_YieldConversionYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229be70
const char * Project_YieldConversionYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229be70: lea    rax,[rip+0xbb75b3]        # 2e5342a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d80a>
    0x229be77: ret
    */
    xp2::unimplemented(0x229be70);
}

// XP2 pending 0x229be80
void Project_YieldConversionYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_YieldConversion * project_YieldConversion, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x229be80: jmp    1ea66f0 <GameCore::Definition::Project_YieldConversion::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x229be80);
}

} // namespace xp2::GameCore::Definition
