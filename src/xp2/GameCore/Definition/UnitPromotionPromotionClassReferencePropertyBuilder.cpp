#include "xp2/GameCore/Definition/UnitPromotionPromotionClassReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2325270
const char * UnitPromotionPromotionClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325270: lea    rax,[rip+0xb3347b]        # 2e586f2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22ad2>
    0x2325277: ret
    */
    xp2::unimplemented(0x2325270);
}

// XP2 pending 0x2325280
void UnitPromotionPromotionClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotion * unitPromotion, const GameCore::Definition::UnitPromotionClass * promotionClassReference) {
    /* XP2 assembly
    0x2325280: jmp    1e74d80 <GameCore::Definition::UnitPromotion::SetPromotionClassReference(GameCore::Definition::UnitPromotionClass const*)@plt>
    */
    xp2::unimplemented(0x2325280);
}

} // namespace xp2::GameCore::Definition
