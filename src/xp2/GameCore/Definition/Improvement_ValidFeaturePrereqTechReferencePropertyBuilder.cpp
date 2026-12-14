#include "xp2/GameCore/Definition/Improvement_ValidFeaturePrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2298e20
const char * Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298e20: lea    rax,[rip+0xbb751e]        # 2e50345 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a725>
    0x2298e27: ret
    */
    xp2::unimplemented(0x2298e20);
}

// XP2 pending 0x2298e30
void Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2298e30: jmp    1e5b820 <GameCore::Definition::Improvement_ValidFeature::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x2298e30);
}

} // namespace xp2::GameCore::Definition
