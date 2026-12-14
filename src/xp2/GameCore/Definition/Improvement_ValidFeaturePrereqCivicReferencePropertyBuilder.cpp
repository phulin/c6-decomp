#include "xp2/GameCore/Definition/Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2298df0
const char * Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298df0: lea    rax,[rip+0xbb74af]        # 2e502a6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a686>
    0x2298df7: ret
    */
    xp2::unimplemented(0x2298df0);
}

// XP2 pending 0x2298e00
void Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2298e00: jmp    1f91350 <GameCore::Definition::Improvement_ValidFeature::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x2298e00);
}

} // namespace xp2::GameCore::Definition
