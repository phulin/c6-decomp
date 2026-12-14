#include "xp2/GameCore/Definition/Improvement_TourismPrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2298c10
const char * Improvement_TourismPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298c10: lea    rax,[rip+0xbb71e4]        # 2e4fdfb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a1db>
    0x2298c17: ret
    */
    xp2::unimplemented(0x2298c10);
}

// XP2 pending 0x2298c20
void Improvement_TourismPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_Tourism * improvement_Tourism, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2298c20: jmp    1f95a80 <GameCore::Definition::Improvement_Tourism::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x2298c20);
}

} // namespace xp2::GameCore::Definition
