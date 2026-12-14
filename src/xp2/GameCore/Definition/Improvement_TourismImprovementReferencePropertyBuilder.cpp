#include "xp2/GameCore/Definition/Improvement_TourismImprovementReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2298b90
const char * Improvement_TourismImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298b90: lea    rax,[rip+0xbb7122]        # 2e4fcb9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a099>
    0x2298b97: ret
    */
    xp2::unimplemented(0x2298b90);
}

// XP2 pending 0x2298bc0
void Improvement_TourismImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_Tourism * improvement_Tourism, const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298bc0: jmp    1f85840 <GameCore::Definition::Improvement_Tourism::SetImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    xp2::unimplemented(0x2298bc0);
}

} // namespace xp2::GameCore::Definition
