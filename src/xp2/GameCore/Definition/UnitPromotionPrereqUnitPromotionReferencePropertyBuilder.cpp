#include "xp2/GameCore/Definition/UnitPromotionPrereqUnitPromotionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2325670
const char * UnitPromotionPrereqUnitPromotionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325670: lea    rax,[rip+0xb3331e]        # 2e58995 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22d75>
    0x2325677: ret
    */
    xp2::unimplemented(0x2325670);
}

// XP2 pending 0x2325680
void UnitPromotionPrereqUnitPromotionReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionPrereq * unitPromotionPrereq, const GameCore::Definition::UnitPromotion * unitPromotionReference) {
    /* XP2 assembly
    0x2325680: jmp    1eacdc0 <GameCore::Definition::UnitPromotionPrereq::SetUnitPromotionReference(GameCore::Definition::UnitPromotion const*)@plt>
    */
    xp2::unimplemented(0x2325680);
}

} // namespace xp2::GameCore::Definition
